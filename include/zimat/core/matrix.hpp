#pragma once
#include <cstddef>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <initializer_list>
#include <type_traits>
#include <limits>
#include <utility>

namespace zimat {


    template<typename T>
    class matrix
    {
    private:
        size_t rows_ = 0;
        size_t cols_ = 0;
        size_t base_numeric_ = 1;
        std::vector<T> data_;

        void validate_shape(size_t rows, size_t cols, size_t base) const;

    public:

        // constructors
        matrix();
        matrix(size_t rows, size_t cols, size_t base_numeric = 1);
        matrix(matrix&& other) noexcept;
        matrix(const matrix& other) = default;

        matrix(
        std::initializer_list<std::initializer_list<T>> values,
        size_t base_numeric = 1
        );

        // base methods
        T& operator()(size_t rows, size_t cols);
        const T& operator()(size_t rows, size_t cols) const;

        matrix& fill(const T& value);
        void resize(size_t rows, size_t cols, size_t base_numeric = 1);
        size_t size() const;

        // linalg
        T det() const;
        T trace() const;

        // ops
        matrix t() const;
        matrix transpose() const;

        matrix& operator=(const matrix& other);
        matrix& operator=(matrix&& other) noexcept;

        matrix operator+(const matrix & other) const;
        matrix& operator+=(const matrix& other);

        matrix operator-(const matrix & other) const;
        matrix& operator-=(const matrix& other);
        matrix operator-() const;

        matrix operator*(const matrix & other) const;

        template<typename S, std::enable_if_t<std::is_arithmetic_v<S>, int> = 0>
        matrix<std::common_type_t<T,S>> operator*(const S& scalar) const;
        
        matrix& operator*=(const T scalar);

        template<typename S, std::enable_if_t<std::is_arithmetic_v<S>, int> = 0>
        matrix<std::common_type_t<T,S>> operator/(const S& scalar) const;
        matrix& operator/=(const T scalar);

        bool operator==(const matrix<T>& other) const;
        bool operator!=(const matrix<T>& other) const;
        matrix& swap_rows(size_t i, size_t j);
        matrix& swap_cols(size_t i, size_t j);

        // bool methods
        bool empty() const;
        bool is_empty() const;

        [[deprecated("Use is_zeros() instead")]]
        bool zeroqxq() const; // ^_^
        

        bool is_zeros() const;
        bool is_square() const;
        bool is_identity() const;
        bool is_diagonal() const;
        bool is_symmetric() const;
        bool is_upper_triangular() const;
        bool is_lower_triangular() const;

        // statistic methods
        T sum() const;

        [[deprecated("Use matrix.sum() instead")]]
        T sum(const matrix& matrix) const;

        T max() const;

        [[deprecated("Use matrix.max() instead")]]
        T max(const matrix& matrix) const;

        T min() const;

        [[deprecated("Use matrix.min() instead")]]
        T min(const matrix& matrix) const;

        T max_in_row(size_t row) const;
        T min_in_row(size_t row) const;
        T max_in_col(size_t col) const;
        T min_in_col(size_t col) const;

        size_t count(const T& value) const;


        // getters
        [[deprecated("Use rows() instead")]]
        size_t get_rows() const;

        [[deprecated("Use cols() instead")]]
        size_t get_cols() const;

        std::vector<T> get_row(size_t row) const;
        std::vector<T> get_col(size_t col) const;
        size_t cols() const;
        size_t rows() const;

        [[deprecated("Use data() instead")]]
        const std::vector<T>& get_data() const;
        const std::vector<T>& data() const;

        [[deprecated("Use base_numeric() instead")]]
        size_t get_base_numeric() const;
        size_t base_numeric() const;

        // setters
        void set_base_numeric(size_t base_numeric);

    };

    template<typename T>
    matrix<T>::matrix(matrix<T>&& other) noexcept {
        *this = std::move(other);
    }

    template<typename T>
    matrix<T>& matrix<T>::operator=(const matrix<T>& other) {
        if (this == &other) {
            return *this;
        }

        matrix<T> copy(other);
        *this = std::move(copy);

        return *this;
    }

    template<typename T>
    matrix<T>& matrix<T>::operator=(matrix<T>&& other) noexcept {
        if (this == &other) {
            return *this;
        }

        rows_ = std::exchange(other.rows_, 0);
        cols_ = std::exchange(other.cols_, 0);
        base_numeric_ = std::exchange(other.base_numeric_, 1);
        data_ = std::move(other.data_);
        other.data_.clear();

        return *this;
    }

    template<typename T>
    void matrix<T>::validate_shape(size_t rows, size_t cols, size_t base) const {

        // Проверка количества элементов
        if (cols != 0 && rows > data_.max_size() / cols) {
            throw std::length_error("Matrix dimensions are too large");
        }

        // Проверка базы индексации
        const size_t extent = std::max(rows, cols);
        constexpr size_t limit = std::numeric_limits<size_t>::max();

        if (extent != 0 && base > limit - (extent - 1)) {
            throw std::invalid_argument("Matrix index base is too large");
        }
    }

    template <typename T>
    inline matrix<T>::matrix(size_t rows, size_t cols, size_t base_numeric) {
        validate_shape(rows, cols, base_numeric);
        rows_ = rows;
        cols_ = cols;
        data_.resize(rows * cols);
        base_numeric_ = base_numeric;
    }

    template <typename T>
    T& matrix<T>::operator()(size_t rows, size_t cols){
        if (rows < base_numeric_ || cols < base_numeric_ ||
            rows - base_numeric_ >= rows_ || cols - base_numeric_ >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        auto index = (rows - base_numeric_) * cols_ + (cols - base_numeric_);
        return data_[index];
    }

    template <typename T>
    const T& matrix<T>::operator()(size_t rows, size_t cols) const {
        if (rows < base_numeric_ || cols < base_numeric_ ||
            rows - base_numeric_ >= rows_ || cols - base_numeric_ >= cols_) {
            throw std::out_of_range("Matrix index out of range");
        }
        const auto index = (rows - base_numeric_) * cols_ + (cols - base_numeric_);
        return data_[index];
    }

    template <typename T>
    void matrix<T>::resize(size_t rows, size_t cols, size_t base_numeric) {
        validate_shape(rows, cols, base_numeric);

        std::vector<T> new_data(rows * cols);

        const size_t copy_rows = std::min(rows_, rows);
        const size_t copy_cols = std::min(cols_, cols);

        for (size_t row = 0; row < copy_rows; ++row) {
            for (size_t col = 0; col < copy_cols; ++col) {
                new_data[row * cols + col] = data_[row * cols_ + col];
            }
        }

        data_.swap(new_data);
        rows_ = rows;
        cols_ = cols;
        base_numeric_ = base_numeric;
    }


    template <typename T>
    size_t matrix<T>::get_rows() const {
            return rows_;
    }

    template <typename T>
    size_t matrix<T>::rows() const {
            return rows_;
    }
        
    template <typename T>
    size_t matrix<T>::get_cols() const
    {
        return cols_;
    }

    template <typename T>
    size_t matrix<T>::cols() const
    {
        return cols_;
    }

    template <typename T>
    const std::vector<T>& matrix<T>::get_data() const
    {
        return data_;
    }

    template <typename T>
    const std::vector<T>& matrix<T>::data() const
    {
        return data_;
    }

    template <typename T>
    size_t matrix<T>::get_base_numeric() const
    {
        return base_numeric_;
    }

    template <typename T>
    size_t matrix<T>::base_numeric() const
    {
        return base_numeric_;
    }

    template <typename T>
    void matrix<T>::set_base_numeric(size_t base_numeric)
    {
        validate_shape(rows_, cols_, base_numeric);
        base_numeric_ = base_numeric;
    }

    template <typename T>
    matrix<T>::matrix() 
    {
        rows_ = 0;
        cols_ = 0;
        base_numeric_= 1;
    }

    template <typename T>
    matrix<T>& matrix<T>::fill(const T& value) {
        std::fill(data_.begin(), data_.end(), value);
        return *this;
    }

    template <typename T>  
    size_t matrix<T>::size() const {
        return rows_*cols_;
    }
    
    template <typename T>
    std::vector<T> matrix<T>::get_row(size_t row) const {
        if (row < base_numeric_ || row - base_numeric_ >= rows_) {
            throw std::out_of_range("Row index out of range");
        }

        row -= base_numeric_;

        return std::vector<T>(
            data_.begin() + row * cols_,
            data_.begin() + (row + 1) * cols_
        );
    }

    template <typename T>
    std::vector<T> matrix<T>::get_col(size_t col) const {
        if (col < base_numeric_ || col - base_numeric_ >= cols_) {
            throw std::out_of_range("Column index out of range");
        }

        col -= base_numeric_;

        std::vector<T> result;
        result.reserve(rows_);

        for (size_t i = 0; i < rows_; ++i) {
            result.push_back(data_[i * cols_ + col]);
        }

        return result;
    }


    // свободные функции aka конструкторы
    template <typename T>
    matrix<T> zeros(size_t rows, size_t cols, size_t base_numeric = 1) {
        return matrix<T>(rows, cols, base_numeric);
    }

    template <typename T>
    matrix<T> identity(size_t size, size_t base_numeric = 1) {
    
        matrix<T> result(size, size, base_numeric);

        for (size_t i = 0; i < size; ++i) {
            const size_t index = base_numeric + i;
            result(index, index) = T{1};
        }

        return result;
    }

    template <typename T>
    matrix<T> ones(size_t rows, size_t cols, size_t base_numeric = 1) {
    
        matrix<T> result(rows, cols,base_numeric);
        result.fill(T{1});
        return result;
    }

    template <typename T>
    matrix<T> diagonal(std::vector<T> diagonal, size_t base_numeric = 1 ) {

        matrix<T> result(diagonal.size(), diagonal.size(), base_numeric);

        for (size_t i = 0; i < diagonal.size(); ++i){
            size_t index = i + base_numeric;
            result(index, index) = diagonal[i];
        }
        return result;
    }

    template <typename T>
    matrix<T>::matrix( std::initializer_list<std::initializer_list<T>> values,
    size_t base_numeric) {

        rows_ = values.size();

        if (values.size() == 0)
            cols_ = 0;
        else {
            cols_ = values.begin()->size();
        }

        validate_shape(rows_, cols_, base_numeric);

        base_numeric_ = base_numeric;

        data_.reserve(rows_*cols_);

        for (const auto& row : values) {
            if (row.size() != cols_) {
                throw std::invalid_argument(
                    "All matrix rows must have the same size"
                );
            }

            data_.insert(data_.end(), row.begin(), row.end());
        }

    }
}

