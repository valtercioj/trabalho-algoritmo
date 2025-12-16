#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

// Variáveis globais voláteis para evitar otimização
volatile int minGlobal = 0;
volatile int maxGlobal = 0;

void minMaxRecursivo(const vector<int>& v, size_t i, int& min, int& max) {
    if (i == v.size()) return;
    if (v[i] < min) min = v[i];
    if (v[i] > max) max = v[i];
    minMaxRecursivo(v, i + 1, min, max);
}

int main() {
    ofstream arquivo("minmax_recursivo.csv");
    arquivo << "Tamanho,Tempo_Total(ns)\n";

    vector<int> tamanhos = {10000, 50000, 100000, 200000, 500000};
   const int REPETICOES = 100000;  // reduzir repetições para evitar stack overflow

    for (int n : tamanhos) {
        vector<int> v(n);
        for (int& x : v) x = rand();

        int min = v[0], max = v[0];

        auto inicio = high_resolution_clock::now();

        for (int i = 0; i < REPETICOES; i++) {
            minMaxRecursivo(v, 0, min, max);
            minGlobal = min;
            maxGlobal = max;
        }

        auto fim = high_resolution_clock::now();

        auto tempoTotal = duration_cast<nanoseconds>(fim - inicio).count();

        arquivo << n << "," << tempoTotal << "\n";
        cout << "Recursivo - Tamanho " << n << " ok\n";
    }

    arquivo.close();
    return 0;
}
