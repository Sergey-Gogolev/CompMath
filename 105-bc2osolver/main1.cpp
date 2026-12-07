#include <iostream>
#include <stdexcept>
#include <cmath> 
#include "solver.cpp"

int main()
{
    try{
        constexpr std::size_t N = 100;
        Solver<N, double, double> S(0.0, 1.0);
        std::array<double, N+1> nodes = S.GetNodes();

        auto g = [](double x) {return 1.0;};
        auto dg = [](double x) {return 0;};
        auto q = [](double x) {return 0;};
        auto p = [](double x) {return - 10 - x;};
        auto f = [](double x) {return x * std::exp(-x);};

        S.SetEquation(g, dg, q, p, f);                      // y'' - (10 + x) * y = x * exp(-x);    0 < x < 15
        S.SetBC(0, 1.0, -10.0, 1.0, 0.0, 15.0);             // y'(0) = -10; y(1) = 15
        std::array<double, N+1> y = S.Solve();

        std::cout << "\nSolution: [";
        for (std::size_t i = 0; i < N + 1; i++)
            std::cout << y[i] << ", ";
        std::cout << "]\n";

    } catch (const std::exception& e){
        std::cerr << e.what() << '\n';
        return 1;
    }
    return 0;    
}
