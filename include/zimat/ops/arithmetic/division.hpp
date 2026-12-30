#pragma once
#include "../../core/matrix.hpp"
#include "../../detail/checked_arithmetic.hpp"
#include <cstddef>
#include <stdexcept>
#include <type_traits>

namespace zimat {

    template <typename T>
    template <typename S, std::enable_if_t<std::is_arithmetic_v<S>, int>>
    matrix<std::common_type_t<T,S>> matrix<T>::operator/(const S& scalar) const {

        if (scalar == S{}) {
            throw std::domain_error("Division by zero");
        }

        using R = std::common_type_t<T,S>;

        matrix<R> temp(rows_, cols_, base_numeric_);

        for (size_t i = 0; i < rows_; ++i)  {
            for (size_t j = 0; j < cols_; ++j) {
                size_t row = i + base_numeric_;
                size_t col = j + base_numeric_;
                detail::check_div<R>((*this)(row,col), scalar);
                temp(row,col) = (*this)(row,col) / scalar;
            }
        }

        return temp;
    }

    template <typename T>
    matrix<T>& matrix<T>::operator/=(const T scalar) {
        if (scalar == T{}) {
            throw std::domain_error("Division by zero");
        }

        for (size_t i = 0; i < data_.size(); ++i) {
            detail::check_div(data_[i], scalar);
        }

        for (auto& value : data_) {
            value /= scalar;
        }

        return *this;
    }

}
