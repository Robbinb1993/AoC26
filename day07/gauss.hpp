#pragma once

#include <vector>
#include <utility>
#include <cmath>
#include <optional>
#include <stdexcept>

class GaussianElimination {
private:
    static constexpr long double EPS = 1e-10L;

    int n_;
    std::vector<std::vector<long double>> A_;

public:
    explicit GaussianElimination(const int n) : n_(n) {}

    void addEquation(const std::vector<std::pair<int, long double>> &terms, const long double v) {
        std::vector<long double> row(n_ + 1, 0);

        for (const auto &[idx, coefficient] : terms)
            row[idx] += coefficient;

        row[n_] = v;
        A_.push_back(std::move(row));
    }

    std::vector<std::optional<long double>> solve() const {
        auto A = A_;

        const int M = int(A.size());
        const int N = n_;

        std::vector<int> pivot(N, -1);

        int row = 0;

        for (int col = 0; col < N && row < M; col++) {
            int maxRow = row;

            for (int k = row + 1; k < M; k++) {
                if (std::abs(A[k][col]) > std::abs(A[maxRow][col]))
                    maxRow = k;
            }

            if (std::abs(A[maxRow][col]) < EPS)
                continue;

            std::swap(A[row], A[maxRow]);
            pivot[col] = row;

            const long double divisor = A[row][col];

            for (int j = col; j <= N; j++)
                A[row][j] /= divisor;

            for (int k = 0; k < M; k++) {
                if (k == row)
                    continue;

                const long double factor = A[k][col];

                if (std::abs(factor) < EPS)
                    continue;

                for (int j = col; j <= N; j++)
                    A[k][j] -= factor * A[row][j];
            }

            row++;
        }

        for (int i = row; i < M; i++) {
            if (std::abs(A[i][N]) > EPS)
                throw std::runtime_error("Inconsistent system");
        }

        std::vector<std::optional<long double>> result(N);

        for (int i = 0; i < N; i++) {
            if (pivot[i] == -1)
                continue;

            const int r = pivot[i];
            bool unique = true;

            for (int j = 0; j < N; j++) {
                if (pivot[j] == -1 && std::abs(A[r][j]) > EPS) {
                    unique = false;
                    break;
                }
            }

            if (unique)
                result[i] = A[r][N];
        }

        return result;
    }
};
