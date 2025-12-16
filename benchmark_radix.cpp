#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <fstream>
#include <cassert>
#include <algorithm>

using namespace std;

/* ===================== RADIX SORT ===================== */

void countingSortPorDigito(vector<int>& arr, vector<int>& output, int exp) {
    const int base = 10;
    int count[base] = {0};

    for (int x : arr)
        count[(x / exp) % base]++;

    for (int i = 1; i < base; i++)
        count[i] += count[i - 1];

    for (int i = arr.size() - 1; i >= 0; i--) {
        int dig = (arr[i] / exp) % base;
        output[--count[dig]] = arr[i];
    }

    arr = output;
}

void radixSort(vector<int>& arr) {
    vector<int> output(arr.size());

    int maxVal = *max_element(arr.begin(), arr.end());

    for (int exp = 1; maxVal / exp > 0; exp *= 10)
        countingSortPorDigito(arr, output, exp);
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
    ofstream csv("radix_sort_benchmark.csv");
    csv << "n,tempo_ms\n";

    mt19937 rng(123456);
    uniform_int_distribution<int> dist(0, 1'000'000'000);

    for (size_t n = 1'000; n <= 20'000'000; n *= 2) {

        vector<int> dados(n);

        for (size_t i = 0; i < n; i++)
            dados[i] = dist(rng);

        // Aquecimento
        volatile int sink = 0;
        for (int i = 0; i < 1000; i++) sink += i;

        auto inicio = chrono::steady_clock::now();
        radixSort(dados);
        auto fim = chrono::steady_clock::now();

        auto tempo = chrono::duration_cast<chrono::milliseconds>(fim - inicio).count();

        assert(estaOrdenado(dados));

        cout << "n = " << n << " -> " << tempo << " ms\n";
        csv << n << "," << tempo << "\n";
    }

    csv.close();
    cout << "\nCSV do Radix Sort gerado com sucesso ✔\n";
    return 0;
}
