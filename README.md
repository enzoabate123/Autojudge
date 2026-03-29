# EDA Judger

Ferramenta de correção automatizada para programas em C enviados via Moodle. O script percorre todas as submissões, compila com `gcc`, executa os casos descritos em `tests.yaml`, gera um relatório HTML/JSON e executa o JPlag para ajudar na detecção de plágio.

## Pré-requisitos

- Python 3.9 ou superior
- `pip` para instalar as dependências Python (`pandas`, `PyYAML`, `tqdm`, `jinja2`, `markupsafe`)
- `gcc` disponível no `PATH` (utilizado pelo `judge.py`)
- Java 11+ (necessário para rodar o `jplag-6.2.0.jar`)

### Setup rápido do ambiente

```bash
python3 -m venv .venv
source .venv/bin/activate  # ou .venv\Scripts\activate no Windows
pip install pandas pyyaml tqdm jinja2 markupsafe
```

## Estrutura das pastas

```
.
├── code/                # Código Python da CLI (main.py, judge.py, report.py, etc.)
│   ├── templates/       # Template HTML usado no relatório
│   └── examples/        # Exemplos auxiliares
├── submissions/         # Arraste aqui os diretórios/exportações vindos do Moodle
├── output/              # Relatórios e CSVs gerados em runtime
├── tests.yaml           # Arquivo padrão com os casos de teste
├── tests_*.yaml         # Outras suítes prontas (T2, hash, lab1...)
└── jplag-6.2.0.jar      # Binário do JPlag utilizado por plagiarism.py
```

A pasta `submissions/` fica vazia no repositório (`.gitkeep` é só um placeholder). Antes de rodar, extraia o `.zip` baixado do Moodle e apenas arraste as pastas dos alunos para dentro desse diretório.

## Executando

Na raiz do repositório:

```bash
python3 code/main.py \
  --submissions-dir submissions \
  --tests tests.yaml \
  --output output/report
```

Parâmetros úteis:

- `--tests` aponta para qualquer um dos arquivos `tests_*.yaml`.
- `--workers` define quantos processos paralelos usar (por padrão é `cpu_count - 1`).
- `--output` é apenas o prefixo; o script salva `report.html` e `report.json` usando esse prefixo e também cria `output/jplag_out` com os resultados do JPlag.

Sempre que rodar o comando acima o pipeline fará automaticamente:

1. Limpeza da pasta `output/jplag_out`.
2. Execução do JPlag com base em `submissions/`.
3. Compilação de todos os projetos com `gcc` e avaliação dos testes declarados no YAML escolhido.
4. Geração de um dataframe com os status (`AC`, `WA`, `CE`, `RE`), mais colunas de plágio, e exportação para HTML/JSON.

## Sobre o `tests.yaml`

O arquivo `tests.yaml` (e suas variações) descreve toda a suíte de testes. Cada item da lista `tests` contém:

| Campo            | Obrigatório | Descrição                                                                 |
|------------------|-------------|---------------------------------------------------------------------------|
| `id`             | Sim         | Nome amigável exibido no relatório.                                      |
| `stdin`          | Não         | Texto enviado para a entrada padrão do programa.                         |
| `expected`       | Sim         | Saída esperada (use `|` para manter quebras e espaços).                   |
| `files`          | Não         | Dicionário `nome_do_arquivo: conteúdo` copiado para o diretório temporário (útil para `entrada.txt` ou outros arquivos que o programa abre). |
| `files_path`     | Não         | Lista de caminhos existentes que serão copiados para o teste.             |
| `rel` / `abs`    | Não         | Tolerâncias específicas para comparações de ponto flutuante nesse teste. |

Existe ainda o bloco opcional `tolerance` no topo do YAML para definir `rel` e `abs` padrões usados na comparação numérica (veja `code/judge.py`). Exemplo minimalista:

```yaml
tolerance:
  rel: 1e-5
  abs: 1e-8
tests:
  - id: exemplo
    stdin: |
      3
      10 20 30
    files:
      entrada.txt: |
        10 20 30
    expected: |  # preserve espaços/linhas
      Resultado: 60
```

Você pode manter várias suítes e alternar pela flag `--tests`. Por exemplo:

```bash
python3 code/main.py -t tests_lab1.yaml
python3 code/main.py -t tests_T2.yaml
```

## Workflow sugerido

1. Coloque os arquivos do Moodle em `submissions/`.
2. Ajuste/duplique o `tests.yaml` conforme o exercício que está sendo corrigido.
3. Rode `python3 code/main.py ...` e aguarde o término.
4. Abra `output/report.html` para analisar os resultados agregados e possíveis plágios (coluna `plag_associados`).
5. Faça commit apenas do código, templates e arquivos de configuração: `submissions/` e `output/` continuam fora do Git por padrão, mantendo o repositório limpo para publicação no GitHub.
