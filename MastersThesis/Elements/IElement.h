#pragma once

/**
* @file IElement.h
* @brief Реализация интерфейса для локальных элементов сетки.
*/

#include "..\New Mathematical objects\DenseMatrix.h"

/**
* @class IElement
* @brief Интерфейс для реализации элементов сетки.
*/
class IElement {
public:
    virtual ~IElement() {}
    
    /**
    * @brief Генерация локальной матрицы.
    * @return Локальная плотная матрица.
    */
    virtual DenseMatrix generate_stiffness_matrix() = 0;
    virtual DenseMatrix generate_mass_matrix() = 0;
    //virtual DenseMatrix generate_stiffness_matrix() = 0;
};