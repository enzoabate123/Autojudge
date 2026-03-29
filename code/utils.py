import unicodedata
import re
import glob
import os
from collections import defaultdict

def sanitize(texto: str, keep_spaces: bool = True) -> str:
    """
    Remove acentos, caracteres especiais e converte para minúsculo.
    
    Args:
        texto (str): string de entrada
        keep_spaces (bool): se True mantém espaços, senão remove tudo
    
    Returns:
        str: string "limpa"
    """
    # normaliza e tira acentos
    texto = unicodedata.normalize("NFD", texto)
    texto = texto.encode("ascii", "ignore").decode("utf-8")
    
    # deixa minúsculo
    texto = texto.lower()
    
    # regex para filtrar
    if keep_spaces:
        texto = re.sub(r"[^a-z0-9 ]", "", texto)
    else:
        texto = re.sub(r"[^a-z0-9]", "", texto)
    
    # remove espaços extras (opcional)
    return " ".join(texto.split())


def _name_from_path(file_path, base_path):
    """
    Extracts the submission directory name from a file path.
    Assumes structure: base_path/submission_name/file
    e.g. temp/student1/main.c -> student1
    """
    relative_path = os.path.relpath(file_path, base_path)
    return relative_path.split(os.sep)[0]

def crawler(temp_path, arq_pattern):
    """"
    Walks through 'temp_path' folders and returns a dictionary with
    the student name and a list of paths to their source files.

    Args:
        temp_path (str): Local da pasta onde estarão as outras pastas com os arquivos
        arq_pattern (str): pattern for the files to be searched (e.g. *.c)
    
    Returns:
        dict[str, list[str]]:
        key: Folder name (student)
        value: list of paths to source files
    """
    path = os.path.join(temp_path, '**', arq_pattern)
    files = glob.glob(path, recursive=True)
    submissions = defaultdict(list)

    for f in files:
        student_name = _name_from_path(f, temp_path)
        submissions[student_name].append(f)

    return submissions
