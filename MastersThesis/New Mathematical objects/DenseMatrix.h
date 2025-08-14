#pragma once

/**
* @file DenseMatrix.h
* @brief Реализация класса для плотной матрицы.
*/

#include <vector>
#include <stdexcept>

/**
* @class DenseMatrix
* @brief Класс для работы с плотными матрицами. 
* 
* Используется как локальная матрица жесткости, масс или Mrr для элемента любой размерности и геометрической сложности.
*/
class DenseMatrix {
private:
    size_t _size;
    std::vector<std::vector<double_t>> _values{};
public:
    DenseMatrix() : _size(0) {}
    DenseMatrix(size_t size) : _size(size) {
        _values.resize(_size);
        for (auto& row : _values)
            row.resize(_size);
    }
    ~DenseMatrix() {}

    /**
    * @brief Получение размера матрицы.
    * @return Размер матрицы в формате size_t (ulong long). 
    */
    inline size_t get_size() const { return _size; }
    
    /**
    * @brief Получение элемента матрицы.
    * @return Элемент матрицы в положении i, j.
    * @throw std::invalid_argument Если индекс выходит за размеры матрицы.
    */
    double_t get_value(size_t i, size_t j) const;

    /**
    * @brief Установка элемента матрицы.
    * @return Ссылка на элемент матрицы в положении i, j.
    * @throw std::invalid_argument Если индекс выходит за размеры матрицы.
    */
    double_t& set_value(size_t i, size_t j);
    
    /**
        * @brief Получение элемента матрицы. (Рекомендуется для не указателей)
        * @return Элемент матрицы в положении i, j.
        * @throw std::invalid_argument Если индекс выходит за размеры матрицы.
    */
    double_t operator()(size_t i, size_t j) const;

    /**
    * @brief Установка элемента матрицы. (Рекомендуется для не указателей)
    * @return Ссылка на элемент матрицы в положении i, j.
    * @throw std::invalid_argument Если индекс выходит за размеры матрицы.
    */
    double_t& operator()(size_t i, size_t j);
};