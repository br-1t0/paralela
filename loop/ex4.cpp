#include <iostream>
#include <omp.h>
#include <vector>
#include <chrono>

using namespace std;

int main()
{

    
    // Exercício 4 — Medindo tempo por thread

    vector<double> x(1000000, 2.0);
    vector<double> y(1000000, 3.0);
    vector<double> z(1000000, 4.0);
    vector<double> a_seq(1000000, 0.0);
    vector<double> a_para(1000000, 0.0);
    int num_threads_usadas = 0;
    vector<double> tempos_por_thread(omp_get_max_threads(), 0.0); // pra guardar o tempo de cada uma
    auto start_total = chrono::high_resolution_clock::now();

    for (size_t i = 0; i < x.size(); i++)
    {
        a_seq[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

#pragma omp parallel // crio o time
    {
        int thread_id = omp_get_thread_num();
#pragma omp single // pra rodar só uma vez a contagem de threads
        {
            num_threads_usadas = omp_get_num_threads(); // sempre confundo com omp get thread num, num thread é pra numeros de threads
        }
        double start_thread = omp_get_wtime();

#pragma omp parallel for schedule(static)
        for (int i = 0; i < x.size(); i++)
        {
            a_para[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
        }
        double end_thread = omp_get_wtime();
        tempos_por_thread[thread_id] = end_thread - start_thread;
    }
    auto end_total = chrono::high_resolution_clock::now();
    auto duration_total = chrono::duration_cast<chrono::microseconds>(end_total - start_total);
    cout << "Tempo total: " << duration_total.count() << endl;
    cout << "Numero de threads : " << num_threads_usadas << endl;
    cout << "Tempo de cada thread: " << endl;
    for (int i = 0; i < num_threads_usadas; i++)
    {
        cout << "Thread " << i << ": " << tempos_por_thread[i] << " s" << endl;
    }

   

    return 0;
}
