from __future__ import annotations
import re, html
from pathlib import Path
from typing import Optional, List, Dict, Any
import pandas as pd
from jinja2 import Environment, FileSystemLoader, select_autoescape
from markupsafe import Markup

_BR_RE = re.compile(r"<br\s*/?>", re.IGNORECASE)
_PRE_OPEN_RE = re.compile(r"<pre[^>]*>", re.IGNORECASE)
_PRE_CLOSE_RE = re.compile(r"</pre\s*>", re.IGNORECASE)

def _normalize_msg(msg: str) -> str:
    if not msg:
        return ""
    s = msg.strip()
    if "&lt;" in s or "&gt;" in s or "&amp;" in s:
        s = html.unescape(s)
    s = _PRE_OPEN_RE.sub("", s)
    s = _PRE_CLOSE_RE.sub("", s)
    s = _BR_RE.sub("\n", s)
    return s

def render_diff_html(msg: str) -> str:
    """Retorna HTML seguro do diff (com + / - / @@ coloridos)."""
    if not msg:
        return ""
    raw = _normalize_msg(msg)
    safe = html.escape(raw)
    colored_lines: List[str] = []
    for line in safe.splitlines():
        if line.startswith("+") and not line.startswith("+++"):
            colored_lines.append(f'<span class="diff-add">{line}</span>')
        elif line.startswith("-") and not line.startswith("---"):
            colored_lines.append(f'<span class="diff-del">{line}</span>')
        elif line.startswith("@@"):
            colored_lines.append(f'<span class="diff-hunk">{line}</span>')
        else:
            colored_lines.append(line)
    body = "\n".join(colored_lines)
    return f'<details><summary>ver detalhes</summary><pre>{body}</pre></details>'

def _status_to_key(status: str) -> str:
    s = (status or "").upper()
    if s in {"AC", "WA", "CE", "RE"}:
        return s
    return "UNK"

def _build_rows(df: pd.DataFrame) -> List[Dict[str, Any]]:
    cols = ["name", "status", "msg", "plag_associados"]
    # Garante que todas as colunas necessárias existem
    for c in cols:
        if c not in df.columns:
            df[c] = ""
    rows = []
    for _, r in df[cols].iterrows():
        plag_text = str(r["plag_associados"]).strip()
        if plag_text:
            plag_html = Markup(f'<div class="plag-box"><strong>Possíveis plágios:</strong><br>{plag_text}</div>')
        else:
            plag_html = ""
        rows.append({
            "name": str(r["name"]) if r["name"] is not None else "",
            "status": _status_to_key(str(r["status"])),
            # Markup para não escapat o HTML que nós mesmos geramos
            "msg_html": Markup(render_diff_html(str(r["msg"]) if r["msg"] is not None else "")),
            "plag_html": plag_html,
        })
    return rows

def generate_html_report(
    df: pd.DataFrame,
    output_path: str,
    title: Optional[str] = "Auto Judge – Relatório",
    templates_dir: Optional[str] = None,
    template_name: str = "report.html",
):
    """
    Renderiza o relatório via Jinja2 usando um template externo.
    - df: DataFrame com colunas ['name', 'status', 'msg']
    - output_path: caminho do .html
    - title: título da página
    - templates_dir: pasta de templates (default: ./templates ao lado do report.py)
    - template_name: nome do template (default: report.html)
    """
    rows = _build_rows(df)

    total = len(df)
    ac = int((df["status"].astype(str).str.upper() == "AC").sum())
    wa = int((df["status"].astype(str).str.upper() == "WA").sum())
    errs = int(df["status"].astype(str).str.upper().isin(["CE", "RE"]).sum())
    susp = int(df.get("plag_associados", "").astype(str).str.strip().ne("").sum())

    base_dir = Path(__file__).parent
    tdir = Path(templates_dir) if templates_dir else (base_dir / "templates")

    env = Environment(
        loader=FileSystemLoader(str(tdir)),
        autoescape=select_autoescape(["html", "xml"]),
        trim_blocks=True,
        lstrip_blocks=True,
    )

    template = env.get_template(template_name)
    html_out = template.render(
        title=title,
        rows=rows,
        stats = {"total": total, "ac": ac, "wa": wa, "errs": errs, "susp": susp},
    )

    Path(output_path).write_text(html_out, encoding="utf-8")