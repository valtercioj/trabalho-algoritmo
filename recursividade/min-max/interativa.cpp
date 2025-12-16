#include <iostream>
#include <vector>
#include <chrono>
#include <fstream>
#include <cstdlib>

using namespace std;
using namespace std::chrono;

volatile int minGlobal = 0;
volatile int maxGlobal = 0;

void minMaxIterativo(const vector<int>& v, int& min, int& max) {
    min = max = v[0];
    for (size_t i = 1; i < v.size(); i++) {
        if (v[i] < min) min = v[i];
        if (v[i] > max) max = v[i];
    }
}

int main() {
    ofstream arquivo("minmax_iterativo.csv");
    arquivo << "Tamanho,Tempo_Total(ns)\n";

    vector<int> tamanhos = {10000, 50000, 100000, 200000, 500000};
    const int REPETICOES = 100000; // agora menor

    for (int n : tamanhos) {
        vector<int> v(n);
        for (int& x : v) x = rand();

        int min = 0, max = 0;

        auto inicio = high_resolution_clock::now();

        for (int i = 0; i < REPETICOES; i++) {
            minMaxIterativo(v, min, max);
            minGlobal = min;
            maxGlobal = max;
        }

        auto fim = high_resolution_clock::now();

        auto tempoTotal = duration_cast<nanoseconds>(fim - inicio).count();

        arquivo << n << "," << tempoTotal << "\n";
        cout << "Iterativo - Tamanho " << n << " ok\n";
    }

    arquivo.close();
    return 0;
}
