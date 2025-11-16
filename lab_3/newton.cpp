#include <stdexcept>
#include <cmath>
#include <functional>

double newton_method(
    std::function<double(double)> f,    // функция, корень которой ищем (принимает double, возвращает double)
    std::function<double(double)> df,   // производная функции df
    double x0,                          // начальное приближение корня
    double tolerance,                   // требуемая точность
    int max_iterations                  // максимальное число итераций
) {
    double x = x0;                      // сохраняем начальное приближение в переменную x

    for (int i = 0; i < max_iterations; ++i) {  // выполняем цикл до max_iterations
        double fx = f(x);                       // вычисляем f(x) в текущей точке x
        double dfx = df(x);                     // вычисляем f'(x) в текущей точке x

        if (std::abs(dfx) < 1e-12) { // проверка производной
            throw std::runtime_error("Производная близка к нулю, метод не применим."); // выброс исключения 
        }

        double x_new = x - fx / dfx; // формула Ньютона

        if (std::abs(x_new - x) < tolerance) { // проверка сходимости
            return x_new;
        }

        x = x_new; // обновление приближения
    }

    throw std::runtime_error("Метод не сошёлся за заданное количество итераций."); // если цикл завершился, но точность не достигнута
}
