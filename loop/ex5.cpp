#include <iostream>
#include <omp.h>
#include <vector>
#include <chrono>

using namespace std;

void schedule_static(int n_threads);
void schedule_dynamic(int n_threads);
int main()
{
    // Exercício 5 — Escalonamento 
    /*
    O schedule static é preferível quando o trabalho a ser executado é uniforme/estável. Isso se deve a sua natureza de dividr igualmente as tarefas para as threads
    Já o schedule dynamic é o oposto, se uma thread termina seu trabalho, ela pega mais tarefas para sempre estar trabalhando até o final do trabalho. Isso é bom por um lado pois
    remove o desbalanceamento natural do static. Porém esse trabalho de sempre ficar atribuindo novas tarefas a threads gera um overhead e um processamento. Logo, é favorável quando 
    o trabalho é não-uniforme/desequilibrado ou imprevisível.
    
    */
    schedule_static(2);
    schedule_dynamic(2);
    schedule_static(4);
    schedule_dynamic(4);
    schedule_static(8);
    schedule_dynamic(8);

    return 0;
}
void schedule_static(int n_threads)
{
    vector<double> x(1000000, 2.0);
    vector<double> y(1000000, 3.0);
    vector<double> z(1000000, 4.0);
    vector<double> a_para(1000000, 0.0);

    auto start_para = chrono::high_resolution_clock::now();
#pragma omp parallel for schedule(static) num_threads(n_threads)
    for (int i = 0; i < x.size(); i++)
    {
        a_para[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    auto end_para = chrono::high_resolution_clock::now();
    auto duration_para = chrono::duration_cast<chrono::microseconds>(end_para - start_para);

    cout << "Tempo paralelo static para "<<n_threads<<": " << duration_para.count() << endl;
}

void schedule_dynamic(int n_threads)
{
    vector<double> x(1000000, 2.0);
    vector<double> y(1000000, 3.0);
    vector<double> z(1000000, 4.0);
    vector<double> a_para(1000000, 0.0);

    auto start_para = chrono::high_resolution_clock::now();
#pragma omp parallel for schedule(dynamic, 1000) num_threads(n_threads)
    for (int i = 0; i < x.size(); i++)
    {
        a_para[i] = (x[i] * x[i]) + (y[i] * y[i]) + (z[i] * z[i]);
    }

    auto end_para = chrono::high_resolution_clock::now();
    auto duration_para = chrono::duration_cast<chrono::microseconds>(end_para - start_para);

    cout << "Tempo paralelo dynamic para "<<n_threads<<": " << duration_para.count() << endl;
}
