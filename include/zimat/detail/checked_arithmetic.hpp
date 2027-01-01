#pragma once
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace zimat::detail {

    // MUL CHECKS
    template<typename T>
    void check_mul(const T& a, const T& b) {
        if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
            constexpr T min = std::numeric_limits<T>::min();
            constexpr T max = std::numeric_limits<T>::max();

            if ((a > 0 and b > 0 and a > max / b) or
                (a > 0 and b < 0 and b < min / a) or
                (a < 0 and b > 0 and a < min / b) or
                (a < 0 and b < 0 and a < max / b)) {
                throw std::overflow_error("Matrix multiplication overflow");
            }
        }
        else if constexpr (std::is_integral_v<T> and std::is_unsigned_v<T>) {
            constexpr T max = std::numeric_limits<T>::max();

            if (b != 0 && a > max / b) {
                throw std::overflow_error("Matrix multiplication overflow");
            }
        }

    }

    template<typename T>
    T checked_mul(const T& a, const T& b) {
        check_mul(a, b);
        return a * b;
    }

    // DIV CHECKS
    template<typename T>
    void check_div(const T& a, const T& b) {
        if (b == T{}) {
            throw std::domain_error("Division by zero");
        }

        if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
            constexpr T min = std::numeric_limits<T>::min();

            if (a == min and b == -1) {
                throw std::overflow_error("Matrix division overflow");
            }
        }
    }

    template<typename T>
    T checked_div(const T& a, const T& b) {
        check_div(a, b);
        return a / b;
    }

    // ADD CHECKS
    template<typename T>
    void check_add(const T& a, const T& b) {
        if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
            constexpr T min = std::numeric_limits<T>::min();
            constexpr T max = std::numeric_limits<T>::max();

            if ((b > 0 and a > max - b) or
                (b < 0 and a < min - b)) {
                throw std::overflow_error("Matrix addition overflow");
            }
        }
    }

    template<typename T>
    T checked_add(const T& a, const T& b) {
        check_add(a, b);
        return a + b;
    }

    // SUB CHECKS
    template<typename T>
    void check_sub(const T& a, const T& b) {
        if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
            constexpr T min = std::numeric_limits<T>::min();
            constexpr T max = std::numeric_limits<T>::max();

            if ((b > 0 and a < min + b) or
                (b < 0 and a > max + b)) {
                throw std::overflow_error("Matrix subtraction overflow");
            }
        }
    }

    template<typename T>
    T checked_sub(const T& a, const T& b) {
        check_sub(a, b);
        return a - b;
    }

    // NEGATE CHECKS
    template<typename T>
    void check_negate(const T& a) {
        if constexpr (std::is_integral_v<T> and std::is_signed_v<T>) {
            if (a == std::numeric_limits<T>::min()) {
                throw std::overflow_error("Matrix negation overflow");
            }
        }
    }

    template<typename T>
    T checked_negate(const T& a) {
        check_negate(a);
        return -a;
    }
}