#pragma once

#include <algorithm>
#include <limits>
#include <cmath>
#include <complex>
#include <cassert>
#include <type_traits>

namespace radiocore::math{
    // 1. 数学常量
    template <typename T>
    inline constexpr T pi = static_cast<T>(3.14159265358979323846264338327950288L);

    template <typename T>
    inline constexpr T two_pi = static_cast<T>(2) * pi<T>;

    // 2. 基础运算
    template <typename T>
    [[nodiscard]] constexpr T clamp(T val, T low, T high) noexcept {
        assert(low <= high && "clamp: low must be <= high");
        return (val < low) ? low : (val > high) ? high : val;
    }

    template <typename T>
    [[nodiscard]] constexpr T norm_sq(const std::complex<T>& z) noexcept{
        static_assert(std::is_floating_point_v<T>, "T must be floating-point");
        return z.real() * z.real() + z.imag() * z.imag();
    }

    template <typename T>
    [[nodiscard]] bool almost_equal(
    T a, T b, T rel_tol = static_cast<T>(1e-9), T abs_tol = static_cast<T>(1e-12)) noexcept {
        static_assert(std::is_floating_point_v<T>, "T must be floating-point");
        assert(rel_tol >= static_cast<T>(0) && abs_tol >= static_cast<T>(0));

        if (a == b) return true;
        if (std::isinf(a) || std::isinf(b)) return false;

        return std::abs(a - b) <= std::max(abs_tol, rel_tol * std::max(std::abs(a), std::abs(b)));
    }  

    // 3. 单位转换
    [[nodiscard]] inline double dB_to_power(double dB) noexcept{
        return std::pow(10.0, dB / 10.0);
    }

    [[nodiscard]] inline double power_to_dB(double power) noexcept{
        return 10.0 * std::log10(power);
    }

    [[nodiscard]] inline double dB_to_amplitude(double dB) noexcept{
        return std::pow(10.0, dB / 20.0);
    }

    [[nodiscard]] inline double amplitude_to_dB(double amplitude) noexcept{
        return 20.0 * std::log10(amplitude);
    }

    [[nodiscard]] constexpr double deg_to_rad(double degrees) noexcept{
        return degrees * pi<double> / 180.0;
    }

    [[nodiscard]] constexpr double rad_to_deg(double radians) noexcept{
        return radians * 180.0 / pi<double>;
    }

    // 4. 特殊数学函数
    [[nodiscard]] inline double sinc(double x) noexcept{
        if(x == 0.0){
            return 1.0;
        }
        const double px = pi<double> * x;
        return std::sin(px) / px;
    }

    template <typename T>
    [[nodiscard]] inline double wrap_phase(double phases) noexcept{
        double wrapped = std::fmod(phases, two_pi<double>);

        if(wrapped >= pi<double>){
            wrapped -= two_pi<double>;
        }else if(wrapped < -pi<double>){
            wrapped += two_pi<double>;
        }
        return wrapped;
    } 

    template <typename T>
    [[nodiscard]] constexpr T next_power_of_two(T x) noexcept {
        static_assert(std::is_unsigned_v<T> && !std::is_same_v<T, bool>, "T must be an unsigned integer type");
        assert(x <= (static_cast<T>(1) << (std::numeric_limits<T>::digits - 1)) &&
            "next_power_of_two: overflow");

        if (x <= static_cast<T>(1)) {
            return static_cast<T>(1);
        }

        --x;
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        if constexpr (sizeof(T) > 1) x |= x >> 8;
        if constexpr (sizeof(T) > 2) x |= x >> 16;
        if constexpr (sizeof(T) > 4) x |= x >> 32;
        return x + static_cast<T>(1);
    }
}
