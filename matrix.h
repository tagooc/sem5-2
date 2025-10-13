#ifndef MATRIX_H
#define MATRIX_H

#include <stdexcept>

typedef struct {
    double** data; // pointer to data
    int rows; // property 1
    int cols; // property 2
} Matrix;

// базовые функции
Matrix create_matrix(int rows, int cols);
void free_matrix(Matrix m);
void matrix_fill_zeros(Matrix* m);

Matrix create_random_matrix(int rows, int cols);


// функции умножения
void matrix_multiply_ijk(Matrix* a, const Matrix* b, const Matrix* c);
void matrix_multiply_ikj(Matrix* a, const Matrix* b, const Matrix* c);
void matrix_multiply_jik(Matrix* a, const Matrix* b, const Matrix* c);
void matrix_multiply_jki(Matrix* a, const Matrix* b, const Matrix* c);
void matrix_multiply_kij(Matrix* a, const Matrix* b, const Matrix* c);
void matrix_multiply_kji(Matrix* a, const Matrix* b, const Matrix* c);


#endif