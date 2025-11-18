#include <iostream>
#include <math.h>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

/*
Exercícios
-------------------------
1. Faça um programa que encontre o desvio padrão amostral.
de um conjunto de valores de  dois milhões de salários de uma
bigtech fictícia espalhadas nas americas. Escolha o nome da sua bigtech,
assim como, dos departamentos e cargos.

*/

int main()
{

    ifstream arquivoLido("salarios.txt");
    if (!arquivoLido.is_open())
    {
        cout << "Erro ao abrir o arquivo de texto" << endl;
        return 1;
    }
    vector<double> salarios;
    double temp_salario = 0;

    while (arquivoLido >> temp_salario)
    {
        salarios.push_back(temp_salario);
    }
    cout << "Total de elementos lidos: " << salarios.size() << endl; // teste
    // calcula média
    double soma = 0;
#pragma omp parallel for reduction(+ : soma) // sintaxe é #pragma omp parallel for reduction(operador:variavel)
    for (size_t i = 0; i < salarios.size(); i++)
    {
        soma += salarios[i]; // cada thread tem sua própria cópia
    }
    // cout << "Soma total: " << soma << endl;
    double media = soma / salarios.size();

    // desvio padrão amostral
    double variancia = 0;
#pragma omp parallel for reduction(+ : variancia)
    for (size_t i = 0; i < salarios.size(); i++)
    {
        double dif = salarios[i] - media;
        variancia += dif * dif;
    }
    variancia = variancia / (salarios.size() - 1);
    double desvio = sqrt(variancia);
    cout << "Media: " << media << endl;
    cout << "Desvio padrao amostral: " << desvio << endl;
}