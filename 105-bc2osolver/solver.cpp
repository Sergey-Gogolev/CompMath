#include <array>

template<std::size_t N, typename X, typename Y>
class Solver{
    private:
        std::array<X, N+1> nodes;
        std::array<Y, N+1> a,b,c,d;
        Y e0, eN;
        X A,B,h;
    public:
        Solver(const X &A,const X &B): A(A), B(B) // Солвер привязан к сетке
        {
            h = (B - A) / N;
            for (std::size_t i = 0; i <= N; i++)
                nodes[i] = A + (B - A) / N * i;
        };

        const std::array<X, N+1> &GetNodes() const {return nodes;}

        template<typename G, typename DG, typename Q, typename P, typename F>
        void SetEquation(G&& g, DG&& dg, Q&& q, P&& p, F&& f) // Составляется матрица системы. Матрица трехдиагональная, с главной диагональю -b[i] и побочными a[i], c[i]
        {
            for (std::size_t i = 1; i < N; i++)
            {
                X xi = nodes[i];
                a[i] = (2 * g(xi) - h * (dg(xi) + q(xi))) / 2;
                b[i] = 2 * g(xi) - p(xi) * h * h;
                c[i] = (2 * g(xi) + h * (dg(xi) + q(xi))) / 2;
                d[i] = h * h * f(xi);
            };
        }

        void SetBC(const Y &A1,const Y &B1,const Y &C1,const Y &A2,const Y &B2,const Y &C2) // Постановкой краевых условий завершается составление матрицы системы
        {
            b[0] = 3 * B1 / (2 * h) - A1; c[0] = 2 * B1 / h; e0 = - B1 / (2 * h);           // Для сохранения порядка аппроксимации на границах используются односторонние формулы 2го порядка
            b[N] = 3 * B2 / (2 * h) + A2; a[0] = - 2 * B2 / h; eN = B2 / (2 * h);           // Матрица теряет трехдиагональный вид
            d[0] = C1; d[N] = - C2;
            a[0] = 0; c[N] = 0;
            
            Y mult = e0 / c[1];                                                             // Произведение элементарных преоброзований возвращает трехдиагональный вид
            d[0] -= mult * d[1]; c[0] += mult * b[1]; b[0] += mult * a[1];
            mult = eN / a[N-1];
            d[N] -= mult * d[N-1]; a[N] += mult * b[N-1]; b[N] += mult * c[N-1];
        }

        const std::array<Y, N+1> Solve() const                                              // СЛАУ решается методом прогонки
        {                                                                                   // см. Е. Н. Аристова, А. И. Лобанов "ПРАКТИЧЕСКИЕ ЗАНЯТИЯ ПО ВЫЧИСЛИТЕЛЬНОЙ МАТЕМАТИКЕ В МФТИ" Часть 2, стр. 73
            std::array<Y, N+1> P, Q, y;
            P[0] = c[0] / b[0]; Q[0] = - d[0] / b[0];
            for (std::size_t i = 1; i < N; i++)
            {
                P[i] = c[i] / (b[i] - a[i] * P[i - 1]); Q[i] = (a[i] * Q[i - 1] - d[i]) / (b[i] - a[i] * P[i - 1]);
            }
            P[N] = 0; Q[N] = (a[N] * Q[N - 1] - d[N]) / (b[N] - a[N] * P[N - 1]);

            y[N] = Q[N];
            for (std::size_t i = N-1; i > 0; i--)
                y[i] = P[i] * y[i + 1] + Q[i];
            y[0] = P[0] * y[1] + Q[0];

            y[0] += e0 / c[1] * y[1];                                                       // Возвращение к столбцу решений оригинальной системы
            y[N] += eN / a[N-1] * y[N-1];

            return y;
        }
};