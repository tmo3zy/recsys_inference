#include <iostream>
#include "matrix.hpp"

Matrix::Matrix(int n){
    M = n;
    N = n;
    values = new double*[n];

    for (int i = 0; i < n; i++)
    {
        values[i] = new double[n];
        values[i][i] = 1;
    }
}

Matrix::Matrix(int m, int n, double fill_value){
    M = m;
    N = n;
    values = new double*[m];

    for (int i = 0; i < m; i++)
    {
        values[i] = new double[n];
        for (int j = 0; j < n; j++) {
            values[i][j] = fill_value;
        }
    }
}


Matrix::Matrix(const Matrix& other) {
    M = other.M;
    N = other.N;
    
    values = new double*[M];
    
    for (int i = 0; i < M; i++) {
        values[i] = new double[N];
        for (int j = 0; j < N; j++) {
            values[i][j] = other.values[i][j];
        }
    }
}

Matrix::Matrix(Matrix&& other) : M(other.M), N(other.N), values(other.values){
    other.M = 0;
    other.N = 0;
    other.values = nullptr;
}

Matrix& Matrix::operator=(const Matrix& other){
    if (this == &other) return *this;
        for (int i = 0; i < M; i++){
        delete[] values[i];
    }
    delete[] values;

        M = other.M;
    N = other.N;
    
    values = new double*[M];
    
    for (int i = 0; i < M; i++) {
        values[i] = new double[N];
        for (int j = 0; j < N; j++) {
            values[i][j] = other.values[i][j];
        }
    }

    return *this;
}

Matrix& Matrix::operator+=(const Matrix& other){
    this->add_in_place(other);
    return *this;
}

Matrix& Matrix::operator*=(double inc){
    for (int i = 0; i < M; i++)
    {
        for (int j = 0; j < N; j++)
        {
            values[i][j] *= inc;
        }
    }
    return *this;
}

Matrix Matrix::operator+(const Matrix& other) const{
    Matrix result(*this);
    result.add_in_place(other);
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const{
    if (M != other.M || N != other.N) {
        throw "Ошибка! Размерности матриц при сложении должны быть одинаковыми";
    }

    Matrix result(*this);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            result.values[i][j] -= other.values[i][j];
        }
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const{
    if (N != other.M) {
        throw "Ошибка! Количество стобцов первой матрицы должно совпадать с количеством строк второй матрицы";
    }

    Matrix dst(M, other.N, 0);
    
    for (int i = 0; i < dst.M; i++)
    {
        for (int j = 0; j < dst.N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
            {
                sum += values[i][k] * other.values[k][j];
            }
            dst.values[i][j] = sum;
        }
    }
    return dst;
}

Matrix Matrix::operator*(double inc) const{
    Matrix result(*this);
    result *= inc;
    return result;
}

Matrix operator*(double inc, const Matrix& m) {
    return m * inc;
}

Matrix operator-(const Matrix& m){
   return m * (-1);
}

Matrix Matrix::operator/(double inc) const{
    Matrix result(*this);
    
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            result.values[i][j] /= inc;
        }
    }
    return result;
}

Matrix& Matrix::operator=(Matrix&& other) {
    if (this == &other){
        return *this;
    }
    
    for (int i = 0; i < M; i++){
        delete[] values[i];
    }
    delete[] values;

    M = other.M;
    N = other.N;
    values = other.values;

    other.M = 0;
    other.N = 0;
    other.values = nullptr;

    return *this;
}

Matrix::~Matrix(){
    for (int i = 0; i < M; i++){
       delete[] values[i];
    }
    delete[] values;
}

double Matrix::get(int i, int j){
    return values[i][j];
}

void Matrix::set(int i, int j, double value){
    values[i][j] = value;
}

int Matrix::get_width(){
    return M;
}

int Matrix::get_height(){
    return N;
}

void Matrix::negate(){
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            values[i][j] *= -1;
        }
    }
}

void Matrix::add_in_place(const Matrix& other){
    if (M != other.M || N != other.N) {
        throw "Ошибка! Размерности матриц при сложении должны быть одинаковыми";
    }

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            values[i][j] += other.values[i][j];
        }
    }
}

Matrix Matrix::multiply(const Matrix& other){
    if (N != other.M) {
        throw "Ошибка! Количество стобцов первой матрицы должно совпадать с количеством строк второй матрицы";
    }

    Matrix dst(M, other.N, 0);
    
    for (int i = 0; i < dst.M; i++)
    {
        for (int j = 0; j < dst.N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
            {
                sum += values[i][k] * other.values[k][j];
            }
            dst.values[i][j] = sum;
        }
    }
    return dst;
}

Matrix& Matrix::operator/=(double inc) {
    for (int i = 0; i < M; i++){
        for (int j = 0; j < N; j++){
            values[i][j] /= inc;
        }
    }
    return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
    if (M != other.M || N != other.N){        
        throw "Ошибка! Размерности матриц при вычитании должны быть одинаковыми";
    }
    for (int i = 0; i < M; i++){
        for (int j = 0; j < N; j++){
            values[i][j] -= other.values[i][j];
        }
    }
    return *this;
}