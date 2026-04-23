#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm> // Para std::swap e std::shuffle
#include <random>    // Para geração de números aleatórios

using namespace std;
using namespace std::chrono;

// --- ESTRUTURAS E ALGORITMOS ---

void insertionSort(vector<int>& v) { 
    int n = v.size(); 
    for (int i = 1; i < n; i++) { 
        int chave = v[i]; 
        int j = i - 1; 
        while (j >= 0 && v[j] > chave) { 
            v[j + 1] = v[j]; 
            j--; 
        } 
        v[j + 1] = chave; 
    } 
}

void quickSort(vector<int>& v, int esquerda, int direita) { 
    int i = esquerda, j = direita; 
    int pivo = v[(esquerda + direita) / 2]; 
    while (i <= j) { 
        while (v[i] < pivo) i++; 
        while (v[j] > pivo) j--; 
        if (i <= j) { 
            swap(v[i], v[j]); 
            i++; 
            j--; 
        } 
    } 
    if (esquerda < j) quickSort(v, esquerda, j); 
    if (i < direita) quickSort(v, i, direita); 
}

int buscaSequencial(const vector<int>& v, int chave) { 
    for (int i = 0; i < (int)v.size(); i++) { 
        if (v[i] == chave) return i; 
    } 
    return -1; 
}

int buscaBinaria(const vector<int>& v, int chave) { 
    int inicio = 0, fim = v.size() - 1; 
    while (inicio <= fim) { 
        int meio = inicio + (fim - inicio) / 2; 
        if (v[meio] == chave) return meio; 
        else if (v[meio] < chave) inicio = meio + 1; 
        else fim = meio - 1; 
    } 
    return -1; 
}

// --- FUNÇÕES AUXILIARES DE MEDIÇÃO ---

void realizarAquecimento() {
    vector<int> dummy(1000, 42);
    insertionSort(dummy); // Apenas para "acordar" o processador
}

int main() { 
    // Requisito: entradas crescentes [cite: 12]
    vector<int> tamanhos = {5000, 10000, 15000, 20000}; 
    int repeticoes = 50; // Aumentado para maior estabilidade estatística 

    // Gerador de números aleatórios
    random_device rd;
    mt19937 g(rd());

    realizarAquecimento();

    for (int n : tamanhos) {
        cout << "--- Tamanho da entrada (N): " << n << " ---" << endl;

        // Preparação dos dados
        vector<int> v_aleatorio(n);
        for (int i = 0; i < n; i++) v_aleatorio[i] = i;
        
        // Para buscas: garantir que o elemento está no final (pior caso O(n)) [cite: 6]
        int chave_busca = n - 1; 

        long long tSeq = 0, tBin = 0, tInsert = 0, tQuick = 0;

        for (int r = 0; r < repeticoes; r++) {
            // 1. Busca Sequencial (múltiplas repetições para medir)
            int resultado1 = 0;
            auto ini = high_resolution_clock::now();
            for (int k = 0; k < 1000; k++) {
                resultado1 += buscaSequencial(v_aleatorio, chave_busca);
            }
            tSeq += duration_cast<nanoseconds>(high_resolution_clock::now() - ini).count();
            volatile int dummy1 = resultado1;

            // 2. Busca Binária (vetor DEVE estar ordenado!)
            vector<int> v_ordenado = v_aleatorio;
            sort(v_ordenado.begin(), v_ordenado.end());
            int resultado2 = 0;
            ini = high_resolution_clock::now();
            for (int k = 0; k < 1000; k++) {
                resultado2 += buscaBinaria(v_ordenado, chave_busca);
            }
            tBin += duration_cast<nanoseconds>(high_resolution_clock::now() - ini).count();
            volatile int dummy2 = resultado2;

            // 3. Insertion Sort (Pior caso: Decrescente) [cite: 6]
            vector<int> v_pior_caso = v_aleatorio;
            reverse(v_pior_caso.begin(), v_pior_caso.end());
            ini = high_resolution_clock::now();
            insertionSort(v_pior_caso);
            tInsert += duration_cast<nanoseconds>(high_resolution_clock::now() - ini).count();

            // 4. Quick Sort (Caso Médio: Aleatório) 
            vector<int> v_quick = v_aleatorio;
            shuffle(v_quick.begin(), v_quick.end(), g);
            ini = high_resolution_clock::now();
            quickSort(v_quick, 0, v_quick.size() - 1);
            tQuick += duration_cast<nanoseconds>(high_resolution_clock::now() - ini).count();
        }

        // Exibição dos resultados médios (divindo por 1000 para compensar as repetições extra)
        cout << "Media Busca Sequencial: " << tSeq / (repeticoes * 1000) << " ns" << endl;
        cout << "Media Busca Binaria:    " << tBin / (repeticoes * 1000) << " ns" << endl;
        cout << "Media Insertion Sort:   " << tInsert / repeticoes << " ns" << endl;
        cout << "Media Quick Sort:       " << tQuick / repeticoes << " ns" << endl;
        cout << "------------------------------------------\n" << endl;
    }

    return 0; 
}