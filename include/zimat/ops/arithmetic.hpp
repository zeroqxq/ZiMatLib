#pragma once
#include "../core/matrix.hpp"
#include <cstddef>
#include <stdexcept>
#include <limits>
#include <type_traits>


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
    matrix<T> matrix<T>::operator-(const matrix<T> & other) const
    {

        if (this->rows_ != other.rows_ or this->cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }
        
        matrix<T> temp(this->rows_, this->cols_, this->base_numeric_);


        for (size_t i = 0; i < temp.data_.size(); ++i) {
            temp.data_[i] = this->data_[i] - other.data_[i];
        }
        return temp;
    }

    template <typename T>
    matrix<T> matrix<T>::operator-() const
    {
        matrix<T> result = *this;

        for (size_t i = 0; i < result.data_.size(); ++i) {
            if constexpr (std::is_integral_v<T> && std::is_signed_v<T>) {
                if (result.data_[i] == std::numeric_limits<T>::min()) {
                    throw std::overflow_error("Matrix negation overflow");
                }
            }

            result.data_[i] = -result.data_[i];
        }

        return result;
    }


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

    template <typename T>
    matrix<T>& matrix<T>::operator-=(const matrix<T>& other) {
        if (base_numeric_ != other.base_numeric_) {
            throw std::invalid_argument("Matrix index bases must match");
        }

        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrix dimensions must match");
        }

        for (size_t i = 0; i < data_.size(); ++i) {
            data_[i] -= other.data_[i];
        }

        return *this;
    }

    template <typename T>
    matrix<T>& matrix<T>::operator*=(const T scalar) {
        for (auto& value : data_) {
            value *= scalar;
        }
        

        return *this;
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
