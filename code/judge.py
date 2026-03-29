import subprocess, shlex
from enum import Enum
from utils import sanitize
import difflib
import math
import os, shutil
import tempfile
from pathlib import Path

class JudgeResult(Enum):
    CE = -1   # Compilation Error
    RE = -2   # Runtime Error
    WA = 0    # Wrong Answer
    AC = 1    # Accepted

# Run C compiler
# path_file = Path to .c file
# out_exe = Output to generated .exe
def __compilador_c(path_files, out_exe):
    cmd = ["gcc"] + path_files + ["-O2", "-std=c17", "-lm", "-o", out_exe]
    return subprocess.run(cmd, capture_output=True, text=True, timeout=30)

# Program runner
# path_exe = Path to .exe file
def __runner_exe(path_exe, input_data=None, timeout_sec=30, cwd=None):
    """
    Executa o binário gerado. Se 'cwd' for informado (diretório de trabalho),
    executa o binário pelo nome do arquivo dentro de 'cwd' para evitar paths
    relativos duplicados (ex.: 'output/output/a.exe').
    """
    try:
        if cwd:
            exe_name = os.path.basename(path_exe)
            # prefixo './' garante execução no diretório atual em Unix
            cmd = [f"./{exe_name}"]
        else:
            # usa caminho absoluto para evitar problemas de path relativo
            cmd = [os.path.abspath(path_exe)]

        res = subprocess.run(
            cmd,
            input=input_data,
            capture_output=True,
            text=True,
            timeout=timeout_sec,
            cwd=cwd
        )
        return res
    except subprocess.TimeoutExpired:
        return None

# Check output
# expected = string variable with expected response
# got = string variable with what compiled program got
def __output_checker(expected: str, got: str, rel_tol=1e-5, abs_tol=1e-8) -> bool:
    """
    Compares two strings with special handling for floating point numbers.
    """
    expected_lines = expected.strip().splitlines()
    got_lines = got.strip().splitlines()

    if len(expected_lines) != len(got_lines):
        return False

    for expected_line, got_line in zip(expected_lines, got_lines):
        expected_tokens = expected_line.strip().split()
        got_tokens = got_line.strip().split()

        if len(expected_tokens) != len(got_tokens):
            return False

        for expected_token, got_token in zip(expected_tokens, got_tokens):
            try:
                # Try to compare as floats
                expected_float = float(expected_token)
                got_float = float(got_token)
                if not math.isclose(expected_float, got_float, rel_tol=rel_tol, abs_tol=abs_tol):
                    return False
            except ValueError:
                # Fallback to string comparison
                if expected_token != got_token:
                    return False
    return True

import difflib

def __generate_diff(expected: str, got: str, context: int = 3) -> str:
    """
    Gera um diff legível entre expected e got.
    - Mostra até `context` linhas de contexto.
    - Marca + linhas adicionadas, - linhas removidas.
    - Retorna string pronta para ser usada no relatório.
    """
    expected_lines = expected.strip().splitlines(keepends=True)
    got_lines = got.strip().splitlines(keepends=True)

    diff = list(difflib.unified_diff(
        expected_lines,
        got_lines,
        fromfile="Expected",
        tofile="Got",
        n=context
    ))

    if not diff:
        return "Outputs are identical."

    # Remove cabeçalhos extras e deixa mais clean
    clean_diff = []
    for line in diff:
        if line.startswith("---") or line.startswith("+++"):
            continue
        elif line.startswith("@@"):
            clean_diff.append(f"\n{line.strip()}\n")
        else:
            clean_diff.append(line.rstrip())

    return "# === DIFF ===\n" + "\n".join(clean_diff) + "\n=== END ==="

def __prepare_test_files(work_dir, test: dict):
    """Cria/atualiza arquivos exigidos pelo teste em work_dir.
    Suporta chaves opcionais no teste:
      - files: {"nome": "conteudo"}
      - files_path: ["caminho/para/arquivo1", ...]
    Retorna lista com paths criados/copiados (para eventual limpeza futura).
    """
    created = []
    files_map = test.get("files", {}) or {}
    for fname, content in files_map.items():
        fpath = os.path.join(work_dir, fname)
        os.makedirs(os.path.dirname(fpath), exist_ok=True)
        with open(fpath, "w", encoding="utf-8") as f:
            f.write(content)
        created.append(fpath)

    for src in test.get("files_path", []) or []:
        if not os.path.isfile(src):
            continue
        dst = os.path.join(work_dir, os.path.basename(src))
        if os.path.abspath(src) != os.path.abspath(dst):
            shutil.copy(src, dst)
        created.append(dst)
    return created

def __run_single_test(out_exe, test: dict, default_rel=1e-5, default_abs=1e-8, timeout_sec=30):
    test_id = str(test.get("id", "unnamed"))
    stdin = test.get("stdin")
    expected = test.get("expected", "")
    rel = float(test.get("rel", default_rel))
    abs_ = float(test.get("abs", default_abs))

    with tempfile.TemporaryDirectory() as tmpdir:
        tmpdir = Path(tmpdir)

        # compilar copia do executável para dentro do tmpdir
        exe_copy = tmpdir / Path(out_exe).name
        shutil.copy(out_exe, exe_copy)

        # criar arquivos de teste
        __prepare_test_files(tmpdir, test)

        r = __runner_exe(str(exe_copy), input_data=stdin,
                         timeout_sec=timeout_sec, cwd=tmpdir)
        if r is None:
            return (JudgeResult.RE, f"## Test {test_id} — RE\nTimeout\n")
        if r.returncode != 0:
            return (JudgeResult.RE, f"## Test {test_id} — RE\nErro (code {r.returncode}):\n{r.stderr}\n")

        got = r.stdout
        if not __output_checker(expected, got, rel_tol=rel, abs_tol=abs_):
            diff = __generate_diff(expected, got)
            return (JudgeResult.WA, f"## Test {test_id} — WA\n{diff}\n")

        return (JudgeResult.AC, f"## Test {test_id} — AC\n")

# Judge Function 

def judge(path_files, out_exe, expected=None, input_data=None, tests=None, compile_timeout=30, run_timeout=30, default_rel=1e-5, default_abs=1e-8):
    """
    Julga uma submissão.
    - Compila uma vez e executa 1..N testes.
    Parâmetros:
      path_files: lista de fontes (.c/.h)
      out_exe: caminho do executável de saída
      expected/input_data: modo legado (1 teste)
      tests: lista de dicionários com casos de teste (novo modo)
      compile_timeout, run_timeout: timeouts (s)
      default_rel, default_abs: tolerâncias padrão
    Retorna (JudgeResult, mensagem)
    """
    # Compilação
    c = __compilador_c(path_files, out_exe)
    if c.returncode != 0:
        error = f"CE:\n {c.stderr}\n"
        return JudgeResult.CE, error

    work_dir = os.path.dirname(os.path.abspath(out_exe)) or None

    # Novo modo: múltiplos testes
    if tests:
        overall = JudgeResult.AC
        parts = []
        for t in tests:
            result, msg = __run_single_test(out_exe, t, default_rel, default_abs, timeout_sec=run_timeout)
            parts.append(msg.rstrip() + "\n")
            # pior resultado prevalece (RE/CE < WA < AC) pelos valores do Enum
            if result.value < overall.value:
                overall = result
        return overall, "".join(parts).rstrip()

    # Modo legado: único teste (mantido p/ compatibilidade)
    r = __runner_exe(out_exe, input_data=input_data, timeout_sec=run_timeout, cwd=work_dir)
    if r is None:
        error = f"Error while trying to run the program '{out_exe}': Time out expired\n"
        return JudgeResult.RE, error

    got = r.stdout
    if not __output_checker(expected or "", got, rel_tol=default_rel, abs_tol=default_abs):
        diff = __generate_diff(expected or "", got)
        result = f"# === DIFF ===\n{diff}\n=== END ==="
        return JudgeResult.WA, result

    return JudgeResult.AC, ""
