#include "matrix.h"
template <typename T>
matrix<T>::matrix(size_t _rows, size_t _cols): 
mT(_rows, vT(_cols)), rows(_rows), cols(_cols) {};

template <typename T>
void matrix<T>::input() {
    std::cout << "Enter arguments of matrix " << rows << "x" << cols << ":" << std::endl;
    for (std::size_t i = 0; i < rows; i++)
        for (std::size_t j = 0; j < cols; j++)
            std::cin >> (*this)[i][j];
}

template <typename T>
void matrix<T>::print() const {
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols - 1; j++){
            std::cout << (*this)[i][j] << "   ";
        }
        std::cout << "| " << (*this)[i][cols - 1] << std::endl;
    }
};


template <typename T>
matrix<T>& matrix<T>::Gauss() {
    size_t cur_col = 0;
    for (size_t k = 0; k < rows && cur_col < cols; k++, cur_col++){

        while(cur_col < cols){ // поиск ведущего элемента в текущем столбце
            size_t cur_row = k;
            T max_val = 0;
            for (size_t i = k; i < rows; i++){
                if (std::abs((*this)[i][cur_col]) > max_val){
                    max_val = std::abs((*this)[i][cur_col]);
                    cur_row = i;
                }
            }
            if (max_val != 0){
                if(cur_row != k){
                    std::swap((*this)[k], (*this)[cur_row]);
                }
                break;
            }
            cur_col++;
        }
        if (cur_col >= cols) break;
        for (size_t i = 0; i < rows; i++){ // преобразования строк
            if (i==k) continue;
            if ((*this)[i][cur_col] == 0) continue;

            T coef = (*this)[i][cur_col] / (*this)[k][cur_col];
            (*this)[i][cur_col] = 0;

            for (size_t j = cur_col + 1; j < cols; j++){
                (*this)[i][j] = (*this)[i][j] - (*this)[k][j] * coef;
            }
        }   
    }
    for (size_t i = 0; i < rows; i++){ // Приведение к единичному виду
        cur_col = 0;
        while(cur_col < cols && (*this)[i][cur_col] == 0){
            cur_col++;
        }
        if (cur_col >= cols) continue; // пропуск нулевой строки
        T cur_val = (*this)[i][cur_col];
        for (size_t j = cur_col; j < cols; j++){
            (*this)[i][j] /= cur_val;
        }
    }
    for (size_t i = 0; i < rows - 1; ++i) { //сортировка строк
        for (size_t j = i + 1; j < rows; ++j) {
            size_t col_i = 0;
            while (col_i < cols && (*this)[i][col_i] == 0)
                ++col_i;
            
            size_t col_j = 0;
            while (col_j < cols && (*this)[j][col_j] == 0)
                ++col_j;
            
            if (col_i > col_j)
                std::swap((*this)[i], (*this)[j]);
        }
    }   
    for (size_t i = 0; i < rows; ++i) { // зануление погрешности (чтобы не выводило -0)
        for (size_t j = 0; j < cols; ++j){
            if (std::abs((*this)[i][j]) < 1e-9){ 
                (*this)[i][j] = 0;
            }
        }
    }

    return *this;
};
template <typename T>
void matrix<T>::comp_check() const{
    for (size_t i = 0; i < rows; i++) { // проверка на совместность
        size_t k = 0;
        for (size_t j = 0; j < cols - 1; j++){
            if ((*this)[i][j] == 0) k++;
        }
        if ((*this)[i][cols - 1] != 0 && k == cols-1){
            throw -1;
        }
    }
}

template <typename T>
void matrix<T>::solution() const{

    for (size_t j = 0; j < cols - 1; j++) {// идем по иксам от х1 до xj 
        std::cout << "x" << j + 1 << " = ";

        bool found = false;
        size_t cur_row = 0;

        for (size_t i = 0; i < rows; i++) {// ищем ведущие элементы
            if ((*this)[i][j] == 1.0) {
            found = true;
            cur_row = i;
            break;
            }
         }

         if (found == true){
            std::cout << (*this)[cur_row][cols - 1]; // выводим их значение

            for (size_t k = 0; k < cols - 1; k++){ // выражаем через свободные
                if (k == j) continue;
                T coeff = (*this)[cur_row][k];
                if (coeff > 0){
                    std::cout << " - " << coeff << "*x" << k + 1;
                }
                if (coeff < 0){
                    std::cout << " + " << -coeff << "*x" << k + 1;
                }
            }
         }
         else{
            std::cout << "x" << j+1; // выводим свободные
         }
         std::cout << std::endl;
    }
}