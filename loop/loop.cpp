#include <iostream>
#include <omp.h>
#include <vector>
#include <chrono>

using namespace std;

int main()
{

    // Exercício 1 — “Hello World” Paralelo
    omp_set_num_threads(4);
#pragma omp parallel
    {
        int thread_id = omp_get_thread_num();
        int max_threads = omp_get_num_threads();
#pragma omp critical
        cout << "Hello world! Eu sou a thread: " << thread_id << " do total de " << max_threads << endl;
    }

    // Exercício 2 — Paralelizando um for simples
    vector<int> vetor(100, 1);
    int seq_soma = 0;
    for (size_t i = 0; i < vetor.size(); i++)
    {
        seq_soma += vetor[i];
    }

    int soma = 0;
#pragma omp parallel for reduction(+ : soma) // o reduction (ou algum outro método) é necessário para evitarmos condição de corrida na soma. Ele cria uma cópia da variável soma para cada thread, juntando-as somente no final
    for (size_t i = 0; i < vetor.size(); i++)
    {
        soma += vetor[i];
    }
    cout << "Soma seq: " << seq_soma << endl;
    cout << "Soma para: " << soma << endl;

    // Exercício 3 — Expressão Vetorial
    vector<double> x(1000000, 2.0);
    vector<double> y(1000000, 3.0);
    vector<double> z(1000000, 4.0);
    vector<double> a_seq(1000000, 0.0);
    vector<double> a_para(1000000, 0.0);
    auto start_seq = chrono::high_resolution_clock::now();

    for (size_t i = 0; i < x.size(); i++)
    {
        a_seq[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }
    auto end_seq = chrono::high_resolution_clock::now();
    auto duration_seq = chrono::duration_cast<chrono::microseconds>(end_seq - start_seq);

    auto start_para = chrono::high_resolution_clock::now();
#pragma omp parallel for schedule(static)
    for (int i = 0; i < x.size(); i++)
    {
        a_para[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    auto end_para = chrono::high_resolution_clock::now();
    auto duration_para = chrono::duration_cast<chrono::microseconds>(end_para - start_para);
    cout << "Tempo sequencial: " << duration_seq.count() << endl;
    cout << "Tempo paralelo: " << duration_para.count() << endl;

    // Exercício 4 — está no arquivo ex4.cpp


    // Exercício 5 — Escalonamento está no arquivo ex5.cpp

    return 0;
}
