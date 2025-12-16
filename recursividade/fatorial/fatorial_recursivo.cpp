#include <iostream>
#include <chrono>
#include <fstream>

using namespace std;
using namespace std::chrono;

// Variável global para impedir otimização
volatile unsigned long long resultadoGlobal = 0;

unsigned long long fatorialRecursivo(int n) {
    if (n <= 1) return 1;
    return n * fatorialRecursivo(n - 1);
}

int main() {
    ofstream arquivo("fatorial_recursivo.csv");
    arquivo << "N,Tempo_Total(ns)\n";

    int entradas[] = {10, 15, 20, 25, 30};
    const int REPETICOES = 100000;

    for (int n : entradas) {
        auto inicio = high_resolution_clock::now();

        for (int i = 0; i < REPETICOES; i++) {
            resultadoGlobal = fatorialRecursivo(n);
        }

        auto fim = high_resolution_clock::now();
        auto tempoTotal = duration_cast<nanoseconds>(fim - inicio).count();

        arquivo << n << "," << tempoTotal << "\n";
        cout << "Recursivo - N=" << n << " processado.\n";
    }

    arquivo.close();
    return 0;
}
