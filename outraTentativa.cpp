#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <omp.h>
#include <chrono>

using namespace std;

int main()
{

    ifstream arquivoLido("dataset.txt");
    if (!arquivoLido.is_open())
    {
        cout << "Erro ao abrir o arquivo de texto" << endl;
        return 1;
    }

    vector<double> pesos;
    vector<double> estaturas;
    double temp_estatura;
    double temp_peso;
    while (arquivoLido >> temp_estatura >> temp_peso)
    {
        estaturas.push_back(temp_estatura);
        pesos.push_back(temp_peso);
    }

    vector<double> frequencia_estatura(9,0);
    vector<double> frequencia_pesos(17,0);

    auto start_time = std::chrono::high_resolution_clock::now();
// double tempo_inicio = omp_get_wtime();
#pragma omp parallel
 {
    vector<double> l_frequencia_estatura(9, 0);
    vector<double> l_frequencia_pesos(17, 0);

#pragma omp for
    for (int i = 0; i < estaturas.size(); i++)
    {

        int indice_estatura = ((estaturas[i] - 140) / 8);
        int indice_peso = ((pesos[i] - 44) / 4);
        if (indice_estatura > 8)
            indice_estatura = 8;
        if (indice_peso > 16)
            indice_peso = 16;
        l_frequencia_estatura[indice_estatura]++;
        l_frequencia_pesos[indice_peso]++;
    }

#pragma omp critical 
{
    for (int i = 0; i < l_frequencia_estatura.size(); i++)
    {
        frequencia_estatura[i] += l_frequencia_estatura[i];
    }

    for (int i = 0; i < l_frequencia_pesos.size(); i++)
    {
        frequencia_pesos[i] += l_frequencia_pesos[i];
    }
}
}
auto end_time = std::chrono::high_resolution_clock::now();
auto duration = end_time - start_time;

vector<double> pontos_medios_estatura;
double e_soma{0};
for (int i = 0; i < frequencia_estatura.size(); i++)
{
    int xi = 144 + (i * 8);
    e_soma += (xi * frequencia_estatura[i]);
    pontos_medios_estatura.push_back(xi);
}

double media_ponderada_estatura = e_soma / 1000;
cout << "A média ponderada das estaturas é: " << media_ponderada_estatura << endl;

vector<double> pontos_medios_pesos;
double p_soma{0};
for (int i = 0; i < frequencia_pesos.size(); i++)
{
    double xi = 46 + (i * 4);
    p_soma += (xi * frequencia_pesos[i]);
    pontos_medios_pesos.push_back(xi);
}

double media_ponderada_peso = p_soma / 1000;
cout << "A média ponderada dos pesos é: " << media_ponderada_peso << endl;

double desvio_soma_estatura{0};
for (int i = 0; i < frequencia_estatura.size(); i++)
{
    desvio_soma_estatura += (pow(pontos_medios_estatura.at(i) - media_ponderada_estatura, 2) * frequencia_estatura[i]);
}

double desvio_padrao_estatura = sqrt(desvio_soma_estatura / 1000);
cout << "O desvio padrão das estaturas é: " << desvio_padrao_estatura << endl;

double desvio_soma_peso{0};
for (int i = 0; i < frequencia_pesos.size(); i++)
{
    desvio_soma_peso += (pow(pontos_medios_pesos.at(i) - media_ponderada_peso, 2) * frequencia_pesos[i]);
}

double desvio_padrao_peso = sqrt(desvio_soma_peso / 1000);
cout << "O desvio padrão dos pesos é: " << desvio_padrao_peso << endl;

double cv_estatura = (desvio_padrao_estatura / media_ponderada_estatura) * 100;
double cv_peso = (desvio_padrao_peso / media_ponderada_peso) * 100;
cout << "O CV das estaturas é: " << cv_estatura << endl;
cout << "O CV dos pesos é: " << cv_peso << endl;
// cout<<"O tempo do loop paralelizado é:  "<< tempo_final << endl;
cout << "O tempo do loop paralelizado é: "
     << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()
     << " microsegundos" << endl;

return 0;
}
