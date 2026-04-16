#include "TridiagonalSolver.h"

#include <stdexcept>

// -----------------------------------------------------------------------------
// Thomas Algorithm (Tridiagonal Matrix Solver / 三对角追赶法)
// 求解三对角线性方程组：A · x = rhs
//
// 矩阵形式（第 i 行）：
// lower[i]·x[i-1]  +  diagonal[i]·x[i]  +  upper[i]·x[i+1]  =  rhs[i]
//
// 输入：
//   lower     下对角线 (i=0 无意义，仅占位)
//   diagonal  主对角线
//   upper     上对角线 (i=n-1 无意义，仅占位)
//   rhs       右端项
//
// -----------------------------------------------------------------------------
//
// ======================== 矩阵结构图解 ========================
//
//  [ d0  u0   0   0  ...  ]  [x0]   =   [r0]
//  [ l1  d1  u1   0  ...  ]  [x1]   =   [r1]
//  [  0  l2  d2  u2  ...  ]  [x2]   =   [r2]
//  [  0   0  l3  d3  ...  ]  [x3]   =   [r3]
//  [  ⋮   ⋮   ⋮   ⋮  ⋱   ]   ⋮        ⋮
//
// 其中：
//    d = diagonal,  l = lower,  u = upper
//
// -----------------------------------------------------------------------------
//
// ===================== 第一步：前向消去 推导 =====================
//
// 第 0 行：
//   d0·x0 + u0·x1 = r0
//   除以 d0 得：
//   x0 + (u0/d0)·x1 = r0/d0
//
// 定义：
//   c'[0] = u0 / d0
//   d'[0] = r0 / d0
// 则：
//   x0 + c'[0]·x1 = d'[0]
//
// 第 i 行 (i ≥ 1)：
//   li·x(i-1) + di·xi + ui·x(i+1) = ri
//
// 代入上一行化简式：x(i-1) = d'(i-1) - c'(i-1)·xi
//
//   li·(d'(i-1)-c'(i-1)·xi) + di·xi + ui·x(i+1) = ri
//
// 整理 xi 项：
//   [ di - li·c'(i-1) ]·xi  +  ui·x(i+1)  =  ri - li·d'(i-1)
//
// 记分母：
//   denom = di - li·c'(i-1)
//
// 递推系数：
//   c'[i] = ui / denom
//   d'[i] = ( ri - li·d'(i-1) ) / denom
//
// 最终每行统一为：
//   xi + c'[i]·x(i+1) = d'[i]
//
// -----------------------------------------------------------------------------
//
// ===================== 第二步：回代求解 推导 =====================
//
// 前向消去后矩阵变为上二对角形式：
//
//  [ 1  c'0   0    0  ... ]
//  [ 0  1   c'1    0  ... ]
//  [ 0  0    1   c'2  ... ]
//  [ 0  0    0    1   ... ]
//
// 最后一行无 x(n)，直接解：
//   x(n-1) = d'(n-1)
//
// 从后往前回代：
//   xi = d'[i] - c'[i] · x(i+1)
//
// -----------------------------------------------------------------------------

std::vector<double> TridiagonalSolver::solve(const std::vector<double>& lower,
                                             const std::vector<double>& diagonal,
                                             const std::vector<double>& upper,
                                             const std::vector<double>& rhs) const {
    const std::size_t n = diagonal.size();
    // Validate all vectors are consistent.
    if (rhs.size() != n || lower.size() != n || upper.size() != n) {
        throw std::invalid_argument("all input vectors must have the same size");
    }
    if (n == 0) {
        return {};
    }

    // c' and d' are modified coefficients in Thomas algorithm.
    std::vector<double> c_prime(n, 0.0);
    std::vector<double> d_prime(n, 0.0);
    std::vector<double> solution(n, 0.0);

    // Forward elimination starts from first row.
    double denom = diagonal[0];
    if (denom == 0.0) {
        throw std::runtime_error("zero pivot encountered in tridiagonal solver");
    }
    c_prime[0] = upper[0] / denom;
    d_prime[0] = rhs[0] / denom;

    for (std::size_t i = 1; i < n; ++i) {
        denom = diagonal[i] - lower[i] * c_prime[i - 1];
        if (denom == 0.0) {
            throw std::runtime_error("zero pivot encountered in tridiagonal solver");
        }
        c_prime[i] = (i + 1 < n) ? upper[i] / denom : 0.0;
        d_prime[i] = (rhs[i] - lower[i] * d_prime[i - 1]) / denom;
    }

    // Back substitution recovers the final x.
    solution[n - 1] = d_prime[n - 1];
    for (std::size_t i = n - 1; i-- > 0;) {
        solution[i] = d_prime[i] - c_prime[i] * solution[i + 1];
    }

    return solution;
}
