#pragma once
#include "../../core/matrix.hpp"
#include <cstddef>
#include <stdexcept>

namespace zimat {

    template <typename T>
    matrix<T> matrix<T>::operator+(const matrix<T> & other) const
    {

        if (this->rows_ != other.rows_ or this->cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }

        matrix<T> temp(this->rows_, this->cols_, this->base_numeric_);

        for (size_t i = 0; i < temp.data_.size(); ++i) {
            temp.data_[i] = this->data_[i] + other.data_[i];
        }
        return temp;

    }

    template <typename T>
    matrix<T>& matrix<T>::operator+=(const matrix<T>& other) {
        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }

        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        for (size_t i = 0; i < data_.size(); ++i) {
            data_[i] += other.data_[i];
        }

        return *this;
    }

}
