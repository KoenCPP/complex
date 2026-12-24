// A complex number as a plain value type. Everything is constexpr, so the
// tests in main.cpp run at compile time.
#pragma once

#include <cmath>
#include <ostream>
#include <stdexcept>

namespace koen {

class complex {
public:
    constexpr complex(double re = 0.0, double im = 0.0) noexcept : re_{re}, im_{im} {}

    [[nodiscard]] constexpr double re() const noexcept { return re_; }
    [[nodiscard]] constexpr double im() const noexcept { return im_; }

    [[nodiscard]] constexpr complex conjugate() const noexcept { return {re_, -im_}; }

    [[nodiscard]] constexpr double modulus_squared() const noexcept { return re_ * re_ + im_ * im_; }

    [[nodiscard]] double modulus() const noexcept {       // std::hypot is not constexpr before C++26
        return std::hypot(re_, im_);
    }

    constexpr complex& operator+=(const complex& other) noexcept {
        re_ += other.re_;
        im_ += other.im_;
        return *this;
    }

    constexpr complex& operator-=(const complex& other) noexcept {
        re_ -= other.re_;
        im_ -= other.im_;
        return *this;
    }

    constexpr complex& operator*=(const complex& other) noexcept {
        const double a = re_;                             // (a + bi)(c + di) = (ac - bd) + (ad + bc)i
        const double b = im_;
        const double c = other.re_;
        const double d = other.im_;
        re_ = a * c - b * d;
        im_ = a * d + b * c;
        return *this;
    }

    constexpr complex& operator/=(const complex& other) {
        const double n = other.modulus_squared();
        if (n == 0.0) throw std::domain_error{"koen::complex: division by zero"};
        *this *= other.conjugate();                       // conjugate() is a copy, so z /= z is safe
        re_ /= n;
        im_ /= n;
        return *this;
    }

    friend constexpr bool operator==(const complex&, const complex&) = default;

private:
    double re_;
    double im_;
};

[[nodiscard]] constexpr complex operator+(complex lhs, const complex& rhs) noexcept { return lhs += rhs; }
[[nodiscard]] constexpr complex operator-(complex lhs, const complex& rhs) noexcept { return lhs -= rhs; }
[[nodiscard]] constexpr complex operator*(complex lhs, const complex& rhs) noexcept { return lhs *= rhs; }
[[nodiscard]] constexpr complex operator/(complex lhs, const complex& rhs)          { return lhs /= rhs; }

[[nodiscard]] constexpr complex operator-(const complex& z) noexcept { return {-z.re(), -z.im()}; }

inline std::ostream& operator<<(std::ostream& os, const complex& z) {
    return os << z.re() << " + " << z.im() << 'i';
}

constexpr complex operator""_i(long double im) noexcept {
    return {0.0, static_cast<double>(im)};
}

} // namespace koen
