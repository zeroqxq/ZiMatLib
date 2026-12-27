#pragma once
#include "../core/matrix.hpp"

namespace zimat {

    template <typename T>
    bool matrix<T>::operator==(const matrix<T>& other) const {
        if (rows_ != other.rows_ ||
            cols_ != other.cols_ ||
            base_numeric_ != other.base_numeric_) {
            return false;
        }

        return data_ == other.data_;
    }

    template <typename T>
    bool matrix<T>::operator!=(const matrix<T>& other) const {
        return !(*this == other);
    }

}
