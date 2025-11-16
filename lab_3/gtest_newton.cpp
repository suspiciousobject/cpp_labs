#include <gtest/gtest.h>
#include "newton.hpp"
#include <cmath>

// Тест 1: Квадратное уравнение x^2 - 4 = 0
TEST(NewtonMethodTest, QuadraticEquation) {
    auto f = [](double x) { return x * x - 4; };
    auto df = [](double x) { return 2 * x; };

    double root = newton_method(f, df, 1.0);
    EXPECT_NEAR(root, 2.0, 1e-6);
}

// Тест 2: Кубическое уравнение x^3 - x - 2 = 0
TEST(NewtonMethodTest, CubicEquation) {
    auto f = [](double x) { return x * x * x - x - 2; };
    auto df = [](double x) { return 3 * x * x - 1; };

    double root = newton_method(f, df, 1.5);
    EXPECT_NEAR(root, -1.5213797, 1e-5);
}

// Тест 3: Синусоидальное уравнение sin(x) = 0, начальное приближение x0 = 3
TEST(NewtonMethodTest, SineEquation) {
    auto f = [](double x) { return std::sin(x); };
    auto df = [](double x) { return std::cos(x); };

    double root = newton_method(f, df, 3.0);
    EXPECT_NEAR(root, M_PI, 1e-6);
}
