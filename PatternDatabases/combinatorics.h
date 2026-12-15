#ifndef RUBIKSCUBE_COMBINATORICS_H
#define RUBIKSCUBE_COMBINATORICS_H

#include <array>
#include <cstdint>

constexpr int MAXN = 12;

// FACT[n] = n!          (dp: f[i] = f[i-1] * i)
inline constexpr std::array<uint32_t, MAXN + 1> FACT = [] {
    std::array<uint32_t, MAXN + 1> f{};
    f[0] = 1;
    for (int i = 1; i <= MAXN; i++) f[i] = f[i - 1] * i;
    return f;
}();

// PICK[n][k] = nPk = n!/(n-k)!   (dp: P(n,k) = P(n,k-1) * (n-k+1), so no division)
inline constexpr auto PICK = [] {
    std::array<std::array<uint32_t, MAXN + 1>, MAXN + 1> p{};
    for (int n = 0; n <= MAXN; n++) {
        p[n][0] = 1;
        for (int k = 1; k <= n; k++) p[n][k] = p[n][k - 1] * (n - k + 1);
    }
    return p;
}();

// CHOOSE[n][k] = nCk   (Pascal's triangle: C(n,k) = C(n-1,k-1) + C(n-1,k))
inline constexpr auto CHOOSE = [] {
    std::array<std::array<uint32_t, MAXN + 1>, MAXN + 1> c{};
    for (int n = 0; n <= MAXN; n++) {
        c[n][0] = 1;
        for (int k = 1; k <= n; k++) c[n][k] = c[n - 1][k - 1] + c[n - 1][k];
    }
    return c;
}();

constexpr uint32_t factorial(uint32_t n)        { return FACT[n]; }
constexpr uint32_t pick(uint32_t n, uint32_t k) { return k > n ? 0 : PICK[n][k]; }
constexpr uint32_t choose(uint32_t n, uint32_t k){ return k > n ? 0 : CHOOSE[n][k]; }

// The build fails if any table value is wrong
static_assert(factorial(12) == 479001600);
static_assert(pick(12, 7) == 3991680 && pick(8, 8) == 40320);
static_assert(choose(12, 7) == 792 && choose(12, 7) * factorial(7) == pick(12, 7));

#endif