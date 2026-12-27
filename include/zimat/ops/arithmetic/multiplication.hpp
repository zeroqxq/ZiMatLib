#pragma once
#include "../../core/matrix.hpp"
#include <cstddef>
#include <stdexcept>
#include <type_traits>

namespace zimat {

    template <typename T>
    matrix<T> matrix<T>::operator*(const matrix<T> & other) const
    {

        if (this->cols_ != other.rows_) {
            throw std::invalid_argument("Invalid matrix dimensions for multiplication");
        }

        matrix<T> temp(this->rows_, other.cols_, this->base_numeric_);

        for (size_t i = 0; i < this->rows_; ++i) {
            for (size_t j = 0; j < other.cols_; ++j) {
                T sum = T{};

                for (size_t k = 0; k < this->cols_; ++k) {
                    sum += this->data_[i * this->cols_ + k] * other.data_[k * other.cols_ + j];
                }

                temp.data_[i * other.cols_ + j] = sum;
            }
        }

        return temp;
    }

    template <typename T>
    template <typename S, std::enable_if_t<std::is_arithmetic_v<S>, int>>
    matrix<std::common_type_t<T,S>> matrix<T>::operator*(const S& scalar) const
    {
        using R = std::common_type_t<T,S>;

        matrix<R> temp(rows_, cols_, base_numeric_);

        for (size_t i = 0; i < rows_; ++i){
            for (size_t j = 0; j < cols_; ++j) {
                size_t row = i + base_numeric_;
                size_t col = j + base_numeric_;
                temp(row,col) = (*this)(row,col) * scalar;
            }
        }

        return temp;
    }

    template <typename S, typename T, std::enable_if_t<std::is_arithmetic_v<S>, int> = 0>
    matrix<std::common_type_t<T,S>> operator*(const S& scalar, const matrix<T>& m) {
        return m * scalar;
    }

    template <typename T>
    matrix<T>& matrix<T>::operator*=(const T scalar) {
        for (auto& value : data_) {
            value *= scalar;
        }

        return *this;
    }

}
