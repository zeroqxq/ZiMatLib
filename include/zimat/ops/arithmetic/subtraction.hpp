#pragma once
#include "../../core/matrix.hpp"
#include "../../detail/checked_arithmetic.hpp"
#include <cstddef>
#include <stdexcept>
namespace zimat {

    template <typename T>
    matrix<T> matrix<T>::operator-(const matrix<T> & other) const
    {

        if (rows_ != other.rows_ or cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }

        matrix<T> temp(rows_, cols_, base_numeric_);

        for (size_t i = 0; i < temp.data_.size(); ++i) {
            detail::check_sub(data_[i], other.data_[i]);
            temp.data_[i] = data_[i] - other.data_[i];
        }
        return temp;
    }

    template <typename T>
    matrix<T> matrix<T>::operator-() const
    {
        matrix<T> result = *this;

        for (size_t i = 0; i < result.data_.size(); ++i) {
            detail::check_negate(result.data_[i]);        
            result.data_[i] = -result.data_[i];
        }

        return result;
    }

    template <typename T>
    matrix<T>& matrix<T>::operator-=(const matrix<T>& other) {
        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }

        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        for (size_t i = 0; i < data_.size(); ++i) {
            detail::check_sub(data_[i], other.data_[i]);
        }

        for (size_t i = 0; i < data_.size(); ++i) {
            data_[i] -= other.data_[i];
        }

        return *this;
    }

}
