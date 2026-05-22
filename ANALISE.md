# Análise Estruturada: EDA Judger

## 1. Visão Geral
O **EDA Judger** é uma ferramenta de correção automatizada para programas em C, projetada para simplificar e agilizar a avaliação de submissões de estudantes feitas por meio do Moodle. A aplicação é executada via linha de comando e gerencia o pipeline completo de correção, englobando extração, compilação, execução de testes unitários baseados em casos de uso configuráveis, e verificação de similaridade de código (plágio).

## 2. Escopo do Projeto
O escopo abrange os seguintes componentes e responsabilidades principais:

### 2.1. Organização de Submissões (`organize_moodle.py`)
- O Moodle exporta os arquivos dos alunos frequentemente com nomes longos e repletos de identificadores (`_assignsubmission_file_`).
- O script tem o papel de ler as submissões dentro da pasta configurada, extrair o identificador real do aluno e reorganizar os arquivos `.c` em subpastas estruturadas (ex: `submissions/ALUNO_ID/codigo.c`).

### 2.2. Execução e Avaliação de Testes (`code/main.py` e `code/judge.py`)
- O sistema percorre as submissões dos estudantes e, em processos paralelos (utilizando `ProcessPoolExecutor`), tenta compilar os arquivos C de cada um utilizando o compilador `gcc`.
- Com o código compilado com sucesso, ele executa os testes definidos num arquivo `tests.yaml`. O YAML descreve as entradas (`stdin`), saídas esperadas (`expected`), tolerância numérica (`rel`, `abs`) e limitação de tempo (`timeout`).
- Ao final, gera status de resultados padronizados como AC (Accepted), WA (Wrong Answer), CE (Compile Error) ou RE (Runtime Error).

### 2.3. Integração com JPlag (`code/plagiarism.py` e `main.py`)
- A ferramenta utiliza o binário Java `jplag-6.2.0.jar` para comparar todas as submissões entre si.
- Analisando a estrutura AST dos programas em C, o JPlag é capaz de apontar similaridade semântica.
- O projeto processa o CSV gerado pelo JPlag, identifica associações entre pares que possuem uma taxa de similaridade acima de 70% e inclui essa métrica diretamente no relatório final, sob a coluna `plag_associados`.

### 2.4. Avaliação e Extração Heurística Customizada (`grade_all.py`)
- Um script customizado (com regras fixadas no código) utilizado em turmas ou laboratórios específicos.
- Depende do utilitário `pdftotext` (pacote `poppler-utils`) para ler relatórios em PDF enviados pelos alunos, buscando por palavras-chave relevantes que complementem a nota.
- Identifica alunos que trabalharam em pares buscando nomes em comum entre os PDFs de resposta e os códigos em C, para então propagar e nivelar a nota.
- Emite o resultado consolidado em um arquivo `notas.csv`.

## 3. Relatório e Feedbacks (`code/report.py`)
- Com os testes validados e a verificação de similaridade executada, o código gera artefatos como um `report.json` e também renderiza (usando o Jinja2) um `report.html`.
- O relatório traz um consolidado visual (dataframe em HTML) sobre as notas de todos os estudantes submetidos à suíte, simplificando imensamente a avaliação manual do professor.

## 4. Tecnologias Empregadas
- **Python (3.9+)**: Linguagem central para o gerenciamento de processos, assincronia e manipulação de arquivos.
- **Pandas**: Agregação dos dados da correção e exportação formatada.
- **PyYAML**: Leitura padronizada da descrição de testes.
- **GCC**: Compilação de código nativo em C.
- **JPlag / Java 11**: Analisador de plágio da Universidade de Würzburg.

## Conclusão
O EDA Judger apresenta uma fundação sólida para automação acadêmica na correção de disciplinas de C, cobrindo o pipeline essencial de maneira autônoma: *Organização -> Compilação -> Testes Isolados -> Validação de Plágio -> Relatório*. Ele minimiza o erro humano, uniformiza as avaliações e previne fraudes através da automação.
