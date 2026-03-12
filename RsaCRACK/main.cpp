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
	int64_t coefficient = 0;
	int64_t next_coefficient = 1;

	int64_t remainder = m;
	int64_t next_remainder = a;

	while (next_remainder != 0)
	{
		int64_t quotient = remainder / next_remainder;

		int64_t updated_coefficient = coefficient - quotient * next_coefficient;
		coefficient = next_coefficient;
		next_coefficient = updated_coefficient;

		int64_t updated_remainder = remainder - quotient * next_remainder;
		remainder = next_remainder;
		next_remainder = updated_remainder;
	}

	if (remainder > 1)
		throw std::runtime_error("no modular inverse");

	if (coefficient < 0)
		coefficient += m;

	return (uint64_t)coefficient;
}

int main() {

	std::cout << "RSA Crack Tool\n";
	std::cout << "1 = Factorize N\n";
	std::cout << "2 = Compute private key\n";
	std::cout << "\nSelect mode: ";

	int mode;
	std::cin >> mode;

	if (mode == 1) {

		u64 n;
		std::cout << "Enter N: ";
		std::cin >> n;

		auto factors = factorize(n);

		std::sort(factors.begin(), factors.end());

		std::cout << "Factors: ";

		for (size_t i = 0; i < factors.size(); i++) {
			std::cout << factors[i];
			if (i + 1 < factors.size())
				std::cout << " * ";
		}

		std::cout << "\n";
	}

	if (mode == 2) {

		u64 n, e;

		std::cout << "Enter N: ";
		std::cin >> n;

		std::cout << "Enter e: ";
		std::cin >> e;

		auto factors = factorize(n);

		std::sort(factors.begin(), factors.end());

		u64 phi = phi_from_factors(factors);

		if (gcd_u64(e, phi) != 1) {
			std::cout << "e and phi are not coprime\n";
			return 0;
		}

		u64 d = mod_inverse(e, phi);

		std::cout << "\nFactors: ";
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
