#pragma once
#include "../../core/matrix.hpp"
#include <cstddef>
#include <limits>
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
                if constexpr (std::is_integral_v<R> and std::is_signed_v<R>) {
                    if (scalar == -1 and (*this)(row,col) == std::numeric_limits<R>::min()) {
                        throw std::overflow_error("Matrix negation overflow");
                    }
                }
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
            if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
                if (scalar == -1 and data_[i] == std::numeric_limits<T>::min()) {
                    throw std::overflow_error("Matrix negation overflow");
                }
            }
        }

        for (auto& value : data_) {
            value /= scalar;
        }

        return *this;
    }

}
