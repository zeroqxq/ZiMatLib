#pragma once
#include "../core/matrix.hpp"
#include "../detail/checked_arithmetic.hpp"
#include <numeric>
#include <cstddef>
#include <stdexcept>
#include <algorithm>

namespace zimat {
    
    template<typename T>
    T matrix<T>::sum() const {
        return std::accumulate(
            data_.begin(),
            data_.end(),
            T{},
            detail::checked_add<T>
        );
    }

    template<typename T>
    T matrix<T>::sum(const matrix& matrix) const {
        return matrix.sum();
    }

    template<typename T>
    T matrix<T>::max() const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get max from empty matrix");
        }
        
        return *std::max_element(data_.begin(), data_.end());
        
    }

    template<typename T>
    T matrix<T>::max(const matrix& matrix) const {
        return matrix.max();
    }

    template<typename T>
    T matrix<T>::min() const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get min from empty matrix");
        }

        return *std::min_element(data_.begin(), data_.end());
    }

    template<typename T>
    T matrix<T>::min(const matrix& matrix) const {
        return matrix.min();
    }

    template<typename T>
    T matrix<T>::max_in_row(size_t row) const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get max from empty matrix");
        }

        auto values = get_row(row);

        if (values.empty()) {
            throw std::domain_error("Cannot get max from empty row");
        }

        return *std::max_element(values.begin(), values.end());
        
    }

    template<typename T>
    T matrix<T>::min_in_row(size_t row) const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get min from empty matrix");
        }
        auto values = get_row(row);

        if (values.empty()) {
            throw std::domain_error("Cannot get min from empty row");
        }

        return *std::min_element(values.begin(), values.end());
    }

    template<typename T>
    T matrix<T>::max_in_col(size_t col) const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get max from empty matrix");
        }
        auto values = get_col(col);

        if (values.empty()) {
            throw std::domain_error("Cannot get max from empty column");
        }

        return *std::max_element(values.begin(), values.end());
    }

    template<typename T>
    T matrix<T>::min_in_col(size_t col) const {
        if (data_.empty()) {
            throw std::domain_error("Cannot get min from empty matrix");
        }
        auto values = get_col(col);

        if (values.empty()) {
            throw std::domain_error("Cannot get min from empty column");
        }

        return *std::min_element(values.begin(), values.end());
    }

    template <typename T>
    size_t matrix<T>::count(const T& value) const {
        return std::count(data_.begin(), data_.end(), value);
    }

}