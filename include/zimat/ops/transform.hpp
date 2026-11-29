#pragma once
#include "../core/matrix.hpp"
#include <cstddef>
#include <vector>

namespace zimat {
    template<typename T>
    matrix<T> matrix<T>::t() const {
        matrix<T> temp(this->cols_, this->rows_, this->base_numeric_);

        for (size_t i = 0; i < this->rows_; ++i) {
            for (size_t j = 0; j < this->cols_; ++j) {
                temp(j + this->base_numeric_, i + this->base_numeric_) =
                    (*this)(i + this->base_numeric_, j + this->base_numeric_);
            }
        }
        return temp;
    }

    template<typename T>
    matrix<T> matrix<T>::transpose() const {
        return this->t();
    }

    template <typename T>
    matrix<T>& matrix<T>::swap_rows(size_t i, size_t j) {
        if (i < base_numeric_ || j < base_numeric_ ||
            i - base_numeric_ >= rows_ ||
            j - base_numeric_ >= rows_) {
            throw std::out_of_range("Row index out of range");
        }

        if (i == j) {
            return *this;
        }

        const size_t row = i - base_numeric_;
        const size_t row2 = j - base_numeric_;

        for (size_t col = 0; col < cols_; ++col) {
            std::swap(
                data_[row * cols_ + col],
                data_[row2 * cols_ + col]
            );
        }

        return *this;
    }

    template <typename T>
    matrix<T>& matrix<T>::swap_cols(size_t i, size_t j) {
        if (i < base_numeric_ || j < base_numeric_ ||
            i - base_numeric_ >= cols_ ||
            j - base_numeric_ >= cols_) {
            throw std::out_of_range("Column index out of range");
        }

        if (i == j) {
            return *this;
        }

        const size_t col = i - base_numeric_;
        const size_t col2 = j - base_numeric_;

        for (size_t row = 0; row < rows_; ++row) {
            std::swap(
                data_[row * cols_ + col],
                data_[row * cols_ + col2]
            );
        }

        return *this;
    }
    
}
