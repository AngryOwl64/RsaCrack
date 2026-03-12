#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <stdexcept>
#include <cstdint>

using u64 = std::uint64_t;
using i64 = std::int64_t;

bool is_prime(u64 n);
std::vector<u64> factorize(u64 n);

static u64 gcd_u64(u64 a, u64 b) {
	while (b != 0) {
		u64 t = a % b;
		a = b;
		b = t;
	}
	return a;
}

static u64 phi_from_factors(const std::vector<u64>& factors) {
	std::unordered_map<u64, int> counts;

	for (u64 p : factors) {
		counts[p]++;
	}

	u64 phi = 1;

	for (auto& kv : counts) {
		u64 p = kv.first;
		int exp = kv.second;

		u64 term = p - 1;

		for (int i = 1; i < exp; ++i)
			term *= p;

		phi *= term;
	}

	return phi;
}

static i64 extended_gcd(i64 a, i64 b, i64& x, i64& y) {
	if (b == 0) {
		x = 1;
		y = 0;
		return a;
	}

	i64 x1, y1;
	i64 g = extended_gcd(b, a % b, x1, y1);

	x = y1;
	y = x1 - (a / b) * y1;

	return g;
}

static uint64_t mod_inverse(uint64_t a, uint64_t m)
{
	int64_t t = 0;
	int64_t new_t = 1;

	int64_t r = m;
	int64_t new_r = a;

	while (new_r != 0)
	{
		int64_t q = r / new_r;

		int64_t temp_t = t - q * new_t;
		t = new_t;
		new_t = temp_t;

		int64_t temp_r = r - q * new_r;
		r = new_r;
		new_r = temp_r;
	}

	if (r > 1)
		throw std::runtime_error("kein inverses");

	if (t < 0)
		t += m;

	return (uint64_t)t;
}

int main() {

	std::cout << "RSA Crack Tool\n";
	std::cout << "1 = Faktorisiere N\n";
	std::cout << "2 = Private Key berechnen\n";
	std::cout << "\nAuswahl: ";

	int mode;
	std::cin >> mode;

	if (mode == 1) {

		u64 n;
		std::cout << "N eingeben: ";
		std::cin >> n;

		auto factors = factorize(n);

		std::sort(factors.begin(), factors.end());

		std::cout << "Faktoren: ";

		for (size_t i = 0; i < factors.size(); i++) {
			std::cout << factors[i];
			if (i + 1 < factors.size())
				std::cout << " * ";
		}

		std::cout << "\n";
	}

	if (mode == 2) {

		u64 n, e;

		std::cout << "N eingeben: ";
		std::cin >> n;

		std::cout << "e eingeben: ";
		std::cin >> e;

		auto factors = factorize(n);

		std::sort(factors.begin(), factors.end());

		u64 phi = phi_from_factors(factors);

		if (gcd_u64(e, phi) != 1) {
			std::cout << "e und phi nicht teilerfremd\n";
			return 0;
		}

		u64 d = mod_inverse(e, phi);

		std::cout << "\nFaktoren: ";
		for (size_t i = 0; i < factors.size(); i++) {
			std::cout << factors[i];
			if (i + 1 < factors.size())
				std::cout << " * ";
		}
		std::cout << "\nphi(N): " << phi;
		std::cout << "\nd: " << d << "\n";
	}

	return 0;
}