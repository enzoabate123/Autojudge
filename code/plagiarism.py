import subprocess, csv, json, pathlib
from typing import Optional

def run_jplag(
        root_dir: str,
        lang: str = "c",
        basecode: Optional[str] = None,
        report_path: str = "output/jplag_out/resultados",
        min_tokens: int = 8,
        similarity_threshold: float = 0.0
        ):
    root = pathlib.Path(root_dir).resolve()
    report_path = pathlib.Path(report_path)

    report_path.parent.mkdir(parents=True, exist_ok=True)

    cmd = ["java", "-jar", "jplag-6.2.0.jar", "-l", lang, "--mode", "run",
           "--csv-export", "-t", str(min_tokens), "-m", 
           str(similarity_threshold),"-r", str(report_path), str(root)
           ]
    
    if basecode:
        cmd[cmd.index("--mode")+3:cmd.index("--mode")+3] = ["-bc", str(pathlib.Path(basecode).resolve())]

    try:
        res = subprocess.run(cmd, check=True, capture_output=True, text=True)

        with open("output/jplag_out/jplag.log", "w", encoding="utf-8") as f:
            f.write(res.stdout)
            f.write(res.stderr)
        print("JPlag finalizado: output/jplag_out/")
    except FileNotFoundError:
        print("[WARN] Java não encontrado. Instale o Java ou verifique seu PATH para rodar o JPlag.")
    except subprocess.CalledProcessError as e:
        print(f"[WARN] Erro ao rodar JPlag: {e}. Verifique se o jplag-6.2.0.jar existe.")
        if e.stdout or e.stderr:
            with open("output/jplag_out/jplag.log", "w", encoding="utf-8") as f:
                f.write(e.stdout)
                f.write(e.stderr)


    print("JPlag finalizado: output/jplag_out/")

    return

if __name__ == "__main__":
    res = run_jplag(
        root_dir="submissions",
        basecode="basecode"
    )
    print(res)