# Análise Empírica de Complexidade de Algoritmos

Trabalho prático que implementa e avalia empiricamente o desempenho de algoritmos de ordenação e busca em função do tamanho da entrada.

## 📋 Descrição

Este projeto realiza um estudo empírico da complexidade de algoritmos, medindo e comparando o tempo de execução de diferentes algoritmos com entradas de tamanhos variados. O objetivo é validar experimentalmente a complexidade teórica dos algoritmos.

## 🔧 Algoritmos Implementados

### Algoritmos de Ordenação
- **Insertion Sort** - Complexidade: O(n²)
  - Implementação com deslocamento de elementos
  - Testado no pior caso (vetor em ordem reversa)

- **Quick Sort** - Complexidade: O(n log n) em média
  - Particionamento em torno de pivô no meio do vetor
  - Testado com vetor aleatório

### Algoritmos de Busca
- **Busca Sequencial** - Complexidade: O(n)
  - Percorre o vetor linearmente até encontrar o elemento
  - Testado em vetor não ordenado

- **Busca Binária** - Complexidade: O(log n)
  - Busca em vetor ordenado dividindo o intervalo pela metade
  - Requer vetor previamente ordenado

## 📊 Metodologia de Testes

- **Tamanhos testados**: 5.000, 10.000, 15.000, 20.000 elementos
- **Repetições**: 50 execuções para cada configuração
- **Medição**: Tempo em nanosegundos (ns) com `chrono::high_resolution_clock`
- **Aquecimento**: Execução prévia para estabilizar cache
- **Resultado**: Média de tempo por execução

## 🚀 Compilação e Execução

### Pré-requisitos
- Compilador C++ com suporte a C++17 (g++, clang ou MSVC)

### Compilar
```bash
g++ -O2 -std=c++17 -o main main.cpp
```

### Executar
```bash
./main
```

Ou no Windows:
```bash
main.exe
```

## 📈 Saída Esperada

O programa exibe para cada tamanho de entrada:
```
--- Tamanho da entrada (N): 5000 ---
Media Busca Sequencial: XXX ns
Media Busca Binaria:    XXX ns
Media Insertion Sort:   XXX ns
Media Quick Sort:       XXX ns
```

## 📁 Estrutura do Projeto

```
.
├── main.cpp          # Código fonte com implementação dos algoritmos
├── README.md         # Este arquivo
└── output/           # Diretório para saída dos resultados
```

## 📝 Análise de Resultados

Ao executar o programa, é possível observar:

1. **Busca Sequencial vs Busca Binária**: A busca binária é significativamente mais rápida para vetores grandes
2. **Insertion Sort vs Quick Sort**: Para tamanhos maiores, Quick Sort é muito mais eficiente
3. **Escalabilidade**: Como os tempos aumentam proporcionalmente ao tamanho da entrada

## 🎯 Objetivos de Aprendizado

- Implementar algoritmos clássicos de ordenação e busca
- Entender a diferença entre complexidade teórica e desempenho empírico
- Aprender técnicas de medição de desempenho em C++
- Analisar e comparar o comportamento de algoritmos

## 👨‍💻 Autor

Erick Felipe Santos da Silva, 
Lucas Eduardo Mangabeira, 
Kalvin Felix Alves Maia.

