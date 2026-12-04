#pragma once

#include <cmath>
#include <complex>
#include <utility>
#include <vector>

class FFT {
private:
    using cd = std::complex<double>;
    static constexpr double PI = 3.14159265358979323846;

    static void transform(std::vector<cd> &a, const bool invert) {
        int n = (int)a.size();

        for (int i = 1, j = 0; i < n; i++) {
            int bit = n >> 1;

            for (; j & bit; bit >>= 1)
                j ^= bit;

            j ^= bit;

            if (i < j)
                std::swap(a[i], a[j]);
        }

        for (int len = 2; len <= n; len <<= 1) {
            double angle = 2 * PI / len * (invert ? -1 : 1);
            cd root(std::cos(angle), std::sin(angle));

            for (int i = 0; i < n; i += len) {
                cd w(1);

                for (int j = 0; j < len / 2; j++) {
                    cd u = a[i + j];
                    cd v = a[i + j + len / 2] * w;

                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;

                    w *= root;
                }
            }
        }

        if (invert) {
            for (auto &x : a)
                x /= n;
        }
    }

public:
    static std::vector<long long> multiply(const std::vector<long long> &a, const std::vector<long long> &b) {
        if (a.empty() || b.empty())
            return {};

        int size = (int)(a.size() + b.size() - 1);
        int n = 1;

        while (n < size)
            n <<= 1;

        std::vector<cd> fa(a.begin(), a.end());
        std::vector<cd> fb(b.begin(), b.end());

        fa.resize(n);
        fb.resize(n);

        transform(fa, false);
        transform(fb, false);

        for (int i = 0; i < n; i++)
            fa[i] *= fb[i];

        transform(fa, true);

        std::vector<long long> result(size);

        for (int i = 0; i < size; i++)
            result[i] = std::llround(fa[i].real());

        return result;
    }
};
