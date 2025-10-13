#include <iostream>
#include "matrix.h"
#include <cstdlib>
#include <ctime> 

/**
 * @brief Создать новую матрицу с заданными размерами
 * @param rows Количество строк (должно быть > 0)
 * @param cols Количество столбцов (должно быть > 0)
 * @return Matrix Структура Matrix с выделенной памятью
 * @exception std::invalid_argument Если размеры не правильные
 * @exception std::bad_alloc Если не удалось выделить память
 */
Matrix create_matrix(int rows, int cols)
{
    if (rows <= 0 || cols <= 0)
    {
        throw std::invalid_argument("Matrix parameters must be positive");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;

    mat.data = new double *[rows];
    if (mat.data == nullptr)
    {
        throw std::bad_alloc();
    }

    for (int i = 0; i < rows; i++)
    {
        mat.data[i] = new double[cols];

        if (mat.data[i] == nullptr)
        {
            for (int j = 0; j < i; j++)
            {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw std::bad_alloc();
        }

        for (int j = 0; j < cols; j++)
        {
            mat.data[i][j] = 0.0;
        }
    }

    return mat;
}

/**
 * @brief Освобождает память, занятую матрицей
 * @param m Матрица, память которую нужно освободить
 */
void free_matrix(Matrix m)
{
    if (m.data == nullptr)
    {
        return;
    }

    for (int i = 0; i < m.rows; i++)
    {
        if (m.data[i] != nullptr)
        {
            delete[] m.data[i];
        }
    }

    delete[] m.data;
}

/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: i, j, k
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_ijk(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}



/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: i, k, j
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_ikj(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            for (int j = 0; j < n; ++j) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}

/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: j, i, k
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_jik(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int j = 0; j < n; ++j) {
        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < n; ++k) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}

/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: j, k, i
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_jki(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int j = 0; j < n; ++j) {
        for (int k = 0; k < n; ++k) {
            for (int i = 0; i < n; ++i) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}

/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: k, i, j
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_kij(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}

/**
 * @brief Умножает матрицы B и C, результат сохраняет в A (A = B × C), порядок: k, j, i
 * @param a Матрица для результата (должна быть правильного размера)
 * @param b Первая матрица для умножения
 * @param c Вторая матрица для умножения
 */
void matrix_multiply_kji(Matrix* a, const Matrix* b, const Matrix* c) {
    if (a == nullptr || b == nullptr || c == nullptr) {
        throw std::invalid_argument("Matrix pointers aren't defined or could not be null");
    }

    if (b->cols != c->rows) {
        throw std::invalid_argument("Wrong Matrix parameters!");
    }

    if (a->rows != b->rows || a->cols != c->cols) {
        throw std::invalid_argument("Result matrix has wrong dimensions");
    }

    int n = a->cols;
    for (int k = 0; k < n; ++k) {
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < n; ++i) {
                a->data[i][j] = a->data[i][j] + b->data[i][k] * c->data[k][j];
            }
        }
    }
}


/**
 * @brief Заполняет матрицу нулями
 * @param m Указатель на матрицу, которую нужно заполнить нулями
 * @exception std::invalid_argument Если указатель на матрицу равен nullptr
 */
void matrix_fill_zeros(Matrix* m) {
    if (m == nullptr) {
        throw std::invalid_argument("Matrix pointer cannot be null");
    }
    if (m->data == nullptr) {
        throw std::invalid_argument("Matrix data is not allocated");
    }

    for (int i = 0; i < m->rows; ++i) {
        for (int j = 0; j < m->cols; ++j) {
            m->data[i][j] = 0.0;
        }
    }
}

/**
 * @brief Создает матрицу и заполняет ее случайными значениями
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Matrix Заполненная случайными значениями матрица
 */
Matrix create_random_matrix(int rows, int cols) {
    Matrix m = create_matrix(rows, cols);
    
    // Инициализируем генератор случайных чисел
    srand(static_cast<unsigned int>(time(nullptr)));
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            // Случайное число от 0.0 до 100.0
            m.data[i][j] = static_cast<double>(rand()) / RAND_MAX * 100.0;
        }
    }
    
    return m;
}