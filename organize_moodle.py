import os
import shutil
import glob
import re

def main():
    base_submissions = "submissions"
    
    # Encontra todas as pastas de laboratório diretamente dentro de submissions
    for lab_folder in os.listdir(base_submissions):
        lab_path = os.path.join(base_submissions, lab_folder)
        
        # Ignora se não for pasta ou for uma pasta de aluno já processada (não contém "assignsubmission")
        if not os.path.isdir(lab_path):
            continue
            
        print(f"Processando diretório Moodle: {lab_path}")
        
        # Pega todos os arquivos dentro do diretório do lab
        files = glob.glob(os.path.join(lab_path, "*"))
        
        for f in files:
            if not os.path.isfile(f):
                continue
                
            filename = os.path.basename(f)
            
            # O formato do Moodle costuma ser: Nome Completo_1234567_assignsubmission_file_nomearquivo.c
            # Vamos tentar extrair o nome identificador
            match = re.split(r'_assignsubmission_(file|onlinetext)_', filename)
            
            if len(match) > 1:
                student_identifier = match[0] # Parte antes do assignsubmission (ex: NOME_ID)
                actual_filename = filename[len(match[0]) + len(match[1]) + 20:] # resto do nome
                # O match[1] tem o tipo (file ou onlinetext). O total a remover é len(student_identifier) + len("_assignsubmission_") + len(match[1]) + len("_")
                
                # Vamos simplificar e pegar apenas o nome original do arquivo (a partir do último fragmento ou usando replace)
                # Mais seguro é:
                separator = f"_assignsubmission_{match[1]}_"
                parts = filename.split(separator)
                if len(parts) == 2:
                    student_identifier = parts[0]
                    actual_filename = parts[1]
                else:
                    student_identifier = parts[0]
                    actual_filename = filename
                    
                student_folder = os.path.join(lab_path, student_identifier)
                os.makedirs(student_folder, exist_ok=True)
                
                new_path = os.path.join(student_folder, actual_filename)
                
                print(f"  Movendo {filename} -> {student_identifier}/{actual_filename}")
                shutil.move(f, new_path)

if __name__ == "__main__":
    main()
