#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <cassert>

using namespace std;

/* ===================== MERGE SORT ===================== */

void merge(vector<int>& arr, vector<int>& aux, int inicio, int meio, int fim) {
    int i = inicio, j = meio + 1, k = inicio;

    for (int x = inicio; x <= fim; x++)
        aux[x] = arr[x];

    while (i <= meio && j <= fim) {
        if (aux[i] <= aux[j])
            arr[k++] = aux[i++];
        else
            arr[k++] = aux[j++];
    }

    while (i <= meio)
        arr[k++] = aux[i++];
}

void mergeSort(vector<int>& arr, vector<int>& aux, int inicio, int fim) {
    if (inicio >= fim) return;

    int meio = inicio + (fim - inicio) / 2;
    mergeSort(arr, aux, inicio, meio);
    mergeSort(arr, aux, meio + 1, fim);
    merge(arr, aux, inicio, meio, fim);
}

/* ===================== UTILIDADES ===================== */

bool estaOrdenado(const vector<int>& v) {
    for (size_t i = 1; i < v.size(); i++)
        if (v[i - 1] > v[i])
            return false;
    return true;
}

/* ===================== MAIN ===================== */

int main() {
    ofstream csv("merge_sort_benchmark.csv");
    csv << "n,tempo_ms\n";

    mt19937 rng(123456);
    uniform_int_distribution<int> dist(0, 1'000'000'000);

    // Começa pequeno e dobra
    for (size_t n = 1'000; n <= 20'000'000; n *= 2) {

        vector<int> dados(n);
        vector<int> aux(n);

        for (size_t i = 0; i < n; i++)
            dados[i] = dist(rng);

        // Aquecimento (evita efeito de cache / clock)
        volatile int sink = 0;
        for (int i = 0; i < 1000; i++) sink += i;

        auto inicio = chrono::steady_clock::now();
        mergeSort(dados, aux, 0, dados.size() - 1);
        auto fim = chrono::steady_clock::now();

        auto tempo = chrono::duration_cast<chrono::milliseconds>(fim - inicio).count();

        assert(estaOrdenado(dados));

        cout << "n = " << n << " -> " << tempo << " ms\n";
        csv << n << "," << tempo << "\n";
    }

    csv.close();
    cout << "\nCSV gerado com sucesso ✔\n";
    return 0;
}
