#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/**
 * @brief нахождение наибольшего общего делителя
 * @param a - первое число
 * @param b - второе чесло
 */
int gcd(int a, int b){
	int new;
	while (b != 0){
		new = b;
		b = a % b;
		a = new;
	}
	return a;
}



int ext_gcd(int a, int b, int* x, int* y){
	int x0 = 1, x1 = 0;
	int y0 = 0, y1 = 1;
	int quotient;
	int remains;
	int new_x, new_y;

	while (b != 0){
		quotient = a / b;
		remains = a % b;

		new_x = x0 - quotient * x1;
		new_y = y0 - quotient * y1;

		x0 = x1;
		x1 = new_x;
		y0 = y1;
		y1 = new_y;

		a = b;
		b = remains;
	}

	*x = x0;
	*y = y0;
	return a;
}



long double fast_pow(long double base, int exp){
	long double result = 1.0;

	while(exp > 0){
		if (exp % 2 == 1){
			result = result * base;
		}

		base = base * base;
		exp = exp / 2;
	}
	return result;
}


int inverse_ext(int a, int n){
	if (n <= 1) return -1;
	int x, y;
	if (ext_gcd(a, n, &x, &y) != 1) return -1;

	return (x % n + n) % n;
}

int fast_pow_mod(int base, int exp, int mod){
	uint64_t result = 1;
	int a = base % mod;

	while(exp > 0){
		if(exp % 2 != 0) result = (result * a) % mod;

		a = (a * a) % mod;
		exp = exp/2;
	}
	return result;
}




int inverse_pow(int a, int n){
	if(n < 2 || gcd(a,n) != 1) return -1;

	return fast_pow_mod(a, n-2, n);
}


int main(){
	int a, b;
	int x, y;
	printf("Введите два числа:\n");

	scanf("%d %d", &a, &b);

	printf("НОД %d\n", gcd(a, b));
	ext_gcd(a, b, &x, &y);
	printf("Расширенный алгоритм Евклида нахождения НОД двух чисел и решения соотношения Безу: %d %d\n", x, y);
	printf("Введите число и степень\n");
	int exp;
	long double base;
	scanf("%Lf %d", &base, &exp);
	long double result = fast_pow(base, exp);
	printf("Быстрое возведение в степень: %Lf\n", result);
	printf("Введите число n\n");
	int n;
	scanf("%d", &n);
	printf("Нахождение мультипликативного обратного элемента для элемента из через расширенный ℤ𝑛,𝑛∈ℕ алгоритм Евклида: %d\n", inverse_ext(a, n));
	printf("Нахождение мультипликативного обратного элемента для элемента из через алгоритм ℤ𝑛,𝑛∈ℕ быстрого возведения в степень: %d\n", inverse_pow(a, n));
}
