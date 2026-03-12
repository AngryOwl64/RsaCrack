#include <cstdint>

using u64 = std::uint64_t;

static uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod)
{
	uint64_t result = 0;
	a %= mod;

	while (b)
	{
		if (b & 1)
			result = (result + a) % mod;

		a = (a * 2) % mod;
		b >>= 1;
	}

	return result;
}

static u64 pow_mod(u64 base, u64 exp, u64 mod) {
	u64 result = 1;
	while (exp > 0) {
		if (exp & 1) {
			result = mul_mod(result, base, mod);
		}
		base = mul_mod(base, base, mod);
		exp >>= 1;
	}
	return result;
}

bool is_prime(u64 n) {
	if (n < 2) {
		return false;
	}

	static constexpr u64 small_primes[] = {
		2ULL, 3ULL, 5ULL, 7ULL, 11ULL, 13ULL, 17ULL, 19ULL,
		23ULL, 29ULL, 31ULL, 37ULL
	};

	for (u64 p : small_primes) {
		if (n % p == 0) {
			return n == p;
		}
	}

	u64 d = n - 1;
	int s = 0;
	while ((d & 1ULL) == 0) {
		d >>= 1;
		++s;
	}

	// deterministisch für uint64_t
	static constexpr u64 bases[] = {
		2ULL, 325ULL, 9375ULL, 28178ULL,
		450775ULL, 9780504ULL, 1795265022ULL
	};

	for (u64 a : bases) {
		if (a % n == 0) {
			continue;
		}

		u64 x = pow_mod(a % n, d, n);
		if (x == 1 || x == n - 1) {
			continue;
		}

		bool probably_prime = false;
		for (int r = 1; r < s; ++r) {
			x = mul_mod(x, x, n);
			if (x == n - 1) {
				probably_prime = true;
				break;
			}
		}

		if (!probably_prime) {
			return false;
		}
	}

	return true;
}