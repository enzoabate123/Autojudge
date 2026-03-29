import os
import sys
import pandas as pd
from pathlib import Path
import yaml
from tqdm import tqdm
from concurrent.futures import ProcessPoolExecutor, as_completed
import argparse
import shutil
def cleanup_jplag_output(output_dir="output"):
    """
    Remove a pasta jplag_out dentro do diretório de saída, se existir.
    """
    jplag_dir = os.path.join(output_dir, "jplag_out")
    shutil.rmtree(jplag_dir, ignore_errors=True)

# importa do seu projeto
from judge import judge
from utils import crawler
from report import generate_html_report
from plagiarism import run_jplag

def grade_one(student_name: str, source_files: list, output_dir: str, tests: list,
              default_rel: float, default_abs: float) -> dict:
    try:
        out_exe = os.path.join(output_dir, f"{student_name}.exe")
        status, msg = judge(
            source_files,
            out_exe,
            tests=tests,
            compile_timeout=30,
            run_timeout=30,
            default_rel=default_rel,
            default_abs=default_abs,
        )
        return {"name": student_name, "status": status.name, "msg": msg}
    except Exception as e:
        return {"name": student_name, "status": "RE", "msg": f"Worker error: {e}"}

def run_batch(submissions_dir: str, tests_yaml: str, output_dir: str, max_workers: int = None, jplag_csv_path: str = None):
    # carrega tests.yaml
    tests_path = Path(tests_yaml)
    if not tests_path.exists():
        raise FileNotFoundError(f"tests.yaml não encontrado em {tests_path}")

    with open(tests_path, "r", encoding="utf-8") as f:
        data = yaml.safe_load(f) or {}
    tests = data.get("tests", [])
    tol = data.get("tolerance", {})
    default_rel = float(tol.get("rel", 1e-5))
    default_abs = float(tol.get("abs", 1e-8))
    if not tests:
        raise ValueError("tests.yaml não contém a lista 'tests'.")

    os.makedirs(output_dir, exist_ok=True)

    # varre submissões
    submissions = crawler(submissions_dir, "*.c")

    # paraleliza
    if max_workers is None:
        max_workers = min(max(1, (os.cpu_count() or 2) - 1), len(submissions) or 1)

    results = []
    with ProcessPoolExecutor(max_workers=max_workers) as ex:
        futures = []
        for student_name, source_files in submissions.items():
            futures.append(ex.submit(grade_one, student_name, source_files, output_dir, tests, default_rel, default_abs))
        for fut in tqdm(as_completed(futures), total=len(futures), desc="Corrigindo alunos"):
            results.append(fut.result())

    df = pd.DataFrame(results, columns=["name", "status", "msg"])
    df = df.sort_values(by="name").reset_index(drop=True)

    return df


def jplag_implementation(jplag_csv_path: str = None, df: pd.DataFrame = None):
    # --- Integração JPlag: adiciona colunas com a maior similaridade por aluno ---
    if jplag_csv_path and Path(jplag_csv_path).exists():
        try:
            sim_df = pd.read_csv(jplag_csv_path)
            # normaliza nomes (caso venham como caminhos)
            def base_name(x: str) -> str:
                if pd.isna(x):
                    return ""
                # pega apenas a última pasta/arquivo (nome da submissão)
                return Path(str(x)).name

            sim_df["a"] = sim_df["submissionName1"].apply(base_name)
            sim_df["b"] = sim_df["submissionName2"].apply(base_name)
            
            # monta lista de matches para cada aluno (pega todos com similarity > 70%)
            matches_by_student = {}

            for _, row in sim_df.iterrows():
                a, b, s = row["a"], row["b"], float(row.get("maxSimilarity", 0.0))
                if s > 0.7:
                    # adiciona A → B
                    matches_by_student.setdefault(a, []).append((b, s))
                    # adiciona B → A
                    matches_by_student.setdefault(b, []).append((a, s))

            # agora cria colunas novas no DF principal
            df["plag_associados"] = df["name"].map(
                lambda n: "<br>".join([f"{sim*100:.2f}% - {par.replace('_assignsubmission_file','')}" for par, sim in matches_by_student.get(n, [])])
            )
        except Exception as e:
            # não quebra o fluxo se o CSV estiver ausente/corrompido
            print(f"[WARN] Falha ao integrar JPlag CSV: {e}", file=sys.stderr)
    else:
        print("[INFO] JPlag CSV não encontrado ou não fornecido. Pulando integração.", file=sys.stderr)
    
    return df

def export(df: pd.DataFrame, args: str):
    html_path = Path(args.output).with_suffix(".html").resolve()
    json_path = Path(args.output).with_suffix(".json").resolve()
    df.to_json(json_path, orient="records")
    generate_html_report(df, Path(args.output).with_suffix(".html"))
    print(f"\nRelatório gerados:")
    print(f"  HTML: file://{html_path}")
    print(f"  JSON: file://{json_path}")

def main():
    p = argparse.ArgumentParser(description="AutoJudge CLI")
    p.add_argument("--submissions-dir", "-s", default="submissions", help="Pasta com as submissões (cada aluno em uma subpasta)")
    p.add_argument("--tests", "-t", default="tests.yaml", help="Arquivo tests.yaml")
    p.add_argument("--output", "-o", default="output/report", help="Prefixo de saída (gera report.html/json ao lado)")
    p.add_argument("--workers", "-w", type=int, default=None, help="Número de processos (default: cpu-1)")
    args = p.parse_args()

    try:
        cleanup_jplag_output("output")
        run_jplag(root_dir=args.submissions_dir)
        df = run_batch(args.submissions_dir, args.tests, args.output, args.workers, jplag_csv_path="output/jplag_out/resultados/results.csv")
        # DEBUG: df = pd.read_json(Path(args.output).with_suffix(".json"))
        df = jplag_implementation(jplag_csv_path="output/jplag_out/resultados/results.csv", df=df)
        export(df, args)
    except Exception as e:
        print(f"Erro: {e}", file=sys.stderr)
        sys.exit(1)

if __name__ == "__main__":
    main()