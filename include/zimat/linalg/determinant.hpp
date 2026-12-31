#pragma once
#include "../core/matrix.hpp"
#include <stdexcept>



namespace zimat {

    template<typename T>
    T matrix<T>::det() const {
        if (!is_square()) {
            throw std::invalid_argument("Determinant is only defined for square matrices");
        }

        if (rows_ == 0) {
            return T{1};
        }

        if (rows_ == 1 and this ->cols_ == 1){
            return data_[0];
        }
        else if (rows_ == 2 and this ->cols_ == 2) {
            T det = data_[0] * data_[3] - data_[1] * data_[2];
            return det;
        }
        else if (rows_ == 3 and cols_ == 3){
            T det =
            data_[0] * data_[4] * data_[8] +
            data_[1] * data_[5] * data_[6] +
            data_[2] * data_[3] * data_[7] -
            data_[2] * data_[4] * data_[6] -
            data_[1] * data_[3] * data_[8] -
            data_[0] * data_[5] * data_[7];
                
            return det;
        
        }
        else {
            throw std::runtime_error("Unsupported matrix size");

        // для вычисления определитиля выше 3 порядка планируется использовать алгоритм барейса (roadmap)
        }
        
    }
}   