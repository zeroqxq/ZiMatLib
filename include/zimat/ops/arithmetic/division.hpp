#pragma once
#include "../../core/matrix.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace zimat {

    template <typename T>
    matrix<T> matrix<T>::operator/(const T& scalar) const {
        if (scalar == T{}) {
            throw std::domain_error("Division by zero");
        }

        matrix<T> temp(this->rows_, this->cols_, this->base_numeric_);

        for (size_t i = 0; i < temp.data_.size(); ++i)  {
            // fixed a bug similar to BUG-001
            if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
                if (scalar == -1 and data_[i] == std::numeric_limits<T>::min()) {
                    throw std::overflow_error("Matrix negation overflow");
                }
            }
            temp.data_[i] = this->data_[i] / scalar;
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
