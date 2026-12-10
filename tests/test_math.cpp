#include "radiocore/math.hpp"

#include <cassert>
#include <cmath>
#include <complex>
#include <iostream>

using namespace radiocore::math;

// 独立判断浮点数
bool near(double actual, double expected){
    return std::abs(actual - expected) <= 1e-10;
}

// 1.数学常量测试
void test_constants(){
    assert(near(pi<double>, 3.141592653589793));
    assert(near(two_pi<double>, 6.283185307179586));
}

// 2.基础运算测试
void test_basic_math(){
    //限幅
    assert(clamp(15, 0, 10) == 10);
    assert(clamp(-5, 0, 10) == 0);
    assert(clamp(5, 0, 10) == 5);
    assert(clamp(0, 0, 10) == 0);

    // 复数模平方
    assert(norm_sq(std::complex<double>(3, 4)) == 25);
    assert(norm_sq(std::complex<double>(0, 0)) == 0);

    // 浮点数近似比较
    assert(almost_equal(0.1 + 0.2, 0.3));
    assert(almost_equal(0.0, 1e-13));
    assert(!almost_equal(1.0, 1.01));
}

// 3. 单位转换测试
void test_conversions() {
    // 功率转换
    assert(near(dB_to_power(20), 100.0));
    assert(near(dB_to_power(0), 1.0));
    assert(near(dB_to_power(-10), 0.1));
    assert(near(power_to_dB(100), 20.0));
    assert(near(power_to_dB(1e-15), -150.0));

    // 幅度转换
    assert(near(dB_to_amplitude(20), 10.0));
    assert(near(dB_to_amplitude(-20), 0.1));
    assert(near(amplitude_to_dB(10), 20.0));

    // 角度转换
    assert(near(deg_to_rad(180), pi<double>));
    assert(near(rad_to_deg(pi<double>), 180.0));

    // 正反转换一致性
    assert(near(power_to_dB(dB_to_power(15)), 15.0));
}

// 4. 特殊数学函数测试
void test_special_math() {
    // sinc
    assert(near(sinc(0), 1.0));
    assert(near(sinc(1), 0.0));
    assert(near(sinc(0.5), 0.6366197723675814));

    // 相位归一化
    assert(near(wrap_phase(0), 0.0));
    assert(near(wrap_phase(pi<double>), -pi<double>));
    assert(near(wrap_phase(1.5 * pi<double>), -0.5 * pi<double>));
    assert(near(wrap_phase(-1.5 * pi<double>), 0.5 * pi<double>));

    // 向上取二次幂
    assert(next_power_of_two(0u) == 1u);
    assert(next_power_of_two(1u) == 1u);
    assert(next_power_of_two(8u) == 8u);
    assert(next_power_of_two(13u) == 16u);
    assert(next_power_of_two(1025u) == 2048u);
}

int main(){
    test_constants();
    test_basic_math();
    test_conversions();
    test_special_math();

    std::cout << "All math tests passed!\n";

    return 0;
}

