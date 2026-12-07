#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

namespace prismatical {

template <std::size_t N>
class Vec {
    static_assert(N > 0, "Vec dimension must be greater than zero");

public:
    constexpr Vec() = default;

    Vec(std::initializer_list<double> values) {
        if (values.size() != N) {
            throw std::invalid_argument("Vec initializer has the wrong dimension");
        }
        std::size_t index = 0;
        for (double value : values) {
            values_[index++] = value;
        }
    }

    constexpr double& operator[](std::size_t index) { return values_[index]; }
    constexpr const double& operator[](std::size_t index) const { return values_[index]; }

    constexpr Vec operator+(const Vec& other) const {
        Vec result;
        for (std::size_t i = 0; i < N; ++i) result[i] = values_[i] + other[i];
        return result;
    }

    constexpr Vec operator-(const Vec& other) const {
        Vec result;
        for (std::size_t i = 0; i < N; ++i) result[i] = values_[i] - other[i];
        return result;
    }

    constexpr Vec operator*(double scalar) const {
        Vec result;
        for (std::size_t i = 0; i < N; ++i) result[i] = values_[i] * scalar;
        return result;
    }

    constexpr double dot(const Vec& other) const {
        double result = 0.0;
        for (std::size_t i = 0; i < N; ++i) result += values_[i] * other[i];
        return result;
    }

    double length() const { return std::sqrt(dot(*this)); }

private:
    std::array<double, N> values_{};
};

}  // namespace prismatical
