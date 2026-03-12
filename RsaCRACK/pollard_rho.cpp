#include <cstdint>
#include <numeric>
#include <random>
#include <vector>

using u64 = std::uint64_t;

bool is_prime(u64 n);

static u64 mul_mod(u64 a, u64 b, u64 mod) {
	u64 result = 0;
	a %= mod;

	while (b > 0) {
		if (b & 1ULL) {
			result = (result + a) % mod;
		}

		a = (a * 2) % mod;
		b >>= 1;
	}

	return result;
}

static u64 f(u64 x, u64 c, u64 mod) {
	return (mul_mod(x, x, mod) + c) % mod;
}

static u64 pollard_rho(u64 n) {
	if ((n & 1ULL) == 0) {
		return 2;
	}

	static std::mt19937_64 rng(std::random_device{}());
	std::uniform_int_distribution<u64> dist(2, n - 2);

	for (;;) {
		u64 x = dist(rng);
		u64 y = x;
		u64 c = dist(rng);
		u64 d = 1;

		while (d == 1) {
			x = f(x, c, n);
			y = f(f(y, c, n), c, n);
			u64 diff = x > y ? x - y : y - x;
			d = std::gcd(diff, n);
		}

		if (d != n) {
			return d;
		}
	}
}

static void factor_recursive(u64 n, std::vector<u64>& factors) {
	if (n == 1) {
		return;
	}

	if (is_prime(n)) {
		factors.push_back(n);
		return;
	}

	u64 divisor = pollard_rho(n);
	factor_recursive(divisor, factors);
	factor_recursive(n / divisor, factors);
}

std::vector<u64> factorize(u64 n) {
	std::vector<u64> factors;

	if (n < 2) {
		return factors;
	}

	factor_recursive(n, factors);
	return factors;
}
