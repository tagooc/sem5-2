#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include "matrix.h"

using namespace std;
using namespace std::chrono;

// Определяем типы функций умножения
typedef void (*MultiplyFunction)(Matrix*, const Matrix*, const Matrix*);

// Структура для хранения результатов
struct BenchmarkResult {
    string algorithm;
    int matrix_size;
    double time_ms;
};

// Массив всех функций умножения
vector<pair<string, MultiplyFunction>> multiply_functions = {
    {"ijk", matrix_multiply_ijk},
    {"ikj", matrix_multiply_ikj},
    {"jik", matrix_multiply_jik},
    {"jki", matrix_multiply_jki},
    {"kij", matrix_multiply_kij},
    {"kji", matrix_multiply_kji}
};

// Функция бенчмарка для одного размера матрицы
vector<BenchmarkResult> benchmark_matrix_size(int size) {
    vector<BenchmarkResult> results;
    
    cout << "Testing matrix size: " << size << "x" << size << endl;
    
    // Создаем матрицы
    Matrix A = create_matrix(size, size);
    Matrix B = create_random_matrix(size, size);
    Matrix C = create_random_matrix(size, size);
    
    // Тестируем каждый алгоритм
    for (const auto& func_pair : multiply_functions) {
        const string& name = func_pair.first;
        MultiplyFunction func = func_pair.second;
        
        // Заполняем A нулями перед каждым умножением
        matrix_fill_zeros(&A);
        
        // Замеряем время
        auto start = high_resolution_clock::now();
        func(&A, &B, &C);
        auto end = high_resolution_clock::now();
        
        // Вычисляем время в миллисекундах
        double duration = duration_cast<microseconds>(end - start).count() / 1000.0;
        
        results.push_back({name, size, duration});
        
        cout << "  " << name << ": " << duration << " ms" << endl;
    }
    
    // Освобождаем память
    free_matrix(A);
    free_matrix(B);
    free_matrix(C);
    
    return results;
}

// Функция для записи результатов в CSV
void write_to_csv(const vector<vector<BenchmarkResult>>& all_results, const string& filename) {
    ofstream file(filename);
    
    // Заголовок CSV
    file << "algorithm,matrix_size,time_ms" << endl;
    
    // Данные
    for (const auto& results : all_results) {
        for (const auto& result : results) {
            file << result.algorithm << "," 
                 << result.matrix_size << "," 
                 << result.time_ms << endl;
        }
    }
    
    file.close();
    cout << "Results saved to: " << filename << endl;
}

int main() {
    // Размеры матриц для тестирования
    vector<int> matrix_sizes = {10, 50, 75, 200, 250, 400, 500};
    
    // Вектор для хранения всех результатов
    vector<vector<BenchmarkResult>> all_results;
    
    // Запускаем бенчмарк для каждого размера
    for (int size : matrix_sizes) {
        auto results = benchmark_matrix_size(size);
        all_results.push_back(results);
        
        // Сохраняем промежуточные результаты после каждого размера
        string filename = "results/MatrixTime" + to_string(size) + ".csv";
        vector<vector<BenchmarkResult>> current_results = {results};
        write_to_csv(current_results, filename);
    }

    // Сохраняем все результаты в один файл
    write_to_csv(all_results, "results/MatrixTimeAll.csv");
    
    cout << "All benchmarks completed!" << endl;
    
    return 0;
}