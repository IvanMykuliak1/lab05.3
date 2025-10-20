#include <iostream>
#include <cmath>
#include <iomanip>

void calculate_next_term(double x, int n, double& current_term, double& sum);
double f(double x);

int main() {
    double t_poch, t_kin;
    int n;

    std::cout << "Enter t_poch: ";
    std::cin >> t_poch;
    std::cout << "Enter t_kin: ";
    std::cin >> t_kin;
    std::cout << "Enter n (number of steps): ";
    std::cin >> n;

    // крок ітерації
    double step = (t_kin - t_poch) / n;

    std::cout << std::right << std::fixed << std::setprecision(5);
    std::cout << "-----------------------------" << std::endl;
    std::cout << "|      t      |   Result    |" << std::endl;
    std::cout << "-----------------------------" << std::endl;

    for (int i = 0; i <= n; ++i) {
        double t = t_poch + i * step;

        //обч f(1+2t) + f^2(f(1)+2f(2t))
        double result = f(1 + 2 * t) + pow(f(f(1) + 2 * f(2 * t)), 2);

        std::cout << "| " << std::setw(11) << t << " | " << std::setw(11) << result << " |" << std::endl;
    }

    std::cout << "-----------------------------" << std::endl;

    return 0;
}

double f(const double x) {
    if (std::abs(x) >= 1.0) {
        // Гілка для |x| >= 1
        double sin_x_squared = pow(sin(x), 2);
        double sin_of_x_squared = sin(x * x);
        double cos_x_squared = pow(cos(x), 2);

        return (sin_x_squared + sin_of_x_squared) / (1.0 + cos_x_squared);
    }
    else {
       

        // Початковий доданок суми (при n=0)  x^1 / 1! = x
        double current_term = x;
        double sum = current_term;

        // Обчислюємо решту 6 доданків (n=1 до n=6)
        for (int n_prev = 0; n_prev < 6; ++n_prev) {
            calculate_next_term(x, n_prev, current_term, sum);
        }

        return (1.0 / (1.0 + x * x)) * sum;
    }
}

void calculate_next_term(const double x, const int n_prev, double& current_term, double& sum) {
    // Рек. ф. :  = a_n * x^4 / ((4n+2)*(4n+3)*(4n+4)*(4n+5))
    double x4 = x * x * x * x;
    double denominator = (4.0 * n_prev + 2.0) * (4.0 * n_prev + 3.0) * (4.0 * n_prev + 4.0) * (4.0 * n_prev + 5.0);

    // Оновл. член
    current_term *= x4 / denominator;

    // Дод. новий член 
    sum += current_term;
}