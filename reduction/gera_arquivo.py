import numpy  as np    
'''
Exercícios
-------------------------
1. Faça um programa que encontre o desvio padrão amostral.
de um conjunto de valores de  dois milhões de salários de uma
bigtech fictícia espalhadas nas americas. Escolha o nome da sua bigtech, 
assim como, dos departamentos e cargos.

'''

nome_bigtech = "Militech"
departamentos = ["Pesquisa", "Infra", "Segurança", "Dados", "Produto"]
cargos = ["Júnior", "Pleno", "Sênior", "Especialista"]

dataset_salario = np.around(np.random.normal(8000,3500,2000000))  #argumentos (media, desvio padrão, quantidade)
deps = np.random.choice(departamentos, size=2000000)
roles = np.random.choice(cargos, size=2000000)

file = open("dataset.txt","x")



   
with open("dataset.txt", "w",encoding="utf-8") as file:
    file.write(f"BigTech: {nome_bigtech}\n")
    file.write(f"Departamentos: {', '.join(departamentos)}\n ")
    file.write(f"Cargos: {', '.join(cargos)} \n")
    file.write("Departamento - Cargo - Salario\n")
    for d, r, s in zip(deps, roles, dataset_salario):
        file.write(f"{d}-{r}-{int(s)}\n")

# arquivo só com salario pra facilitar no C++
with open("salarios.txt", "w") as file:
    for s in dataset_salario:
        file.write(f"{int(s)}\n")