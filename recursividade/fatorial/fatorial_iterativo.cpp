#include <iostream>
#include <chrono>
#include <fstream>

using namespace std;
using namespace std::chrono;

// Variável global para impedir otimização
volatile unsigned long long resultadoGlobal = 0;

unsigned long long fatorialIterativo(int n) {
    unsigned long long f = 1;
    for (int i = 2; i <= n; i++) {
        f *= i;
    }
    return f;
}

int main() {
    ofstream arquivo("fatorial_iterativo.csv");
    arquivo << "N,Tempo_Total(ns)\n";

    int entradas[] = {10, 15, 20, 25, 30};
    const int REPETICOES = 1000000;

    for (int n : entradas) {
        auto inicio = high_resolution_clock::now();

        for (int i = 0; i < REPETICOES; i++) {
            resultadoGlobal = fatorialIterativo(n);
        }

        auto fim = high_resolution_clock::now();
        auto tempoTotal = duration_cast<nanoseconds>(fim - inicio).count();

        arquivo << n << "," << tempoTotal << "\n";
        cout << "Iterativo - N=" << n << " processado.\n";
    }

    arquivo.close();
    return 0;
}
