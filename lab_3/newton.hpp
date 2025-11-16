#include <functional>

double newton_method(
    std::function<double(double)> f,
    std::function<double(double)> df,
    double x0,
    double tolerance = 1e-7,
    int max_iterations = 100
);
