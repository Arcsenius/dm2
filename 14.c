#include <stdio.h>
#include <stdint.h>
#include <assert.h>

/**
 * @brief нахождение наибольшего общего делителя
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
	int y0 = 1, y1 = 0;
	int quotient;
	int remains;
	int new_x, new_y;

	while (b != 0){
		quotient = b / a;
		remains = b % a;

		new_x = x0 - quotient * x1;
		new_y = y0 - quotient * y1;

		x0 = x1;
		x1 = new_x;
		y0 = y1;
		y1 = new_y;

		a = b;
		d = remains;
	}

	*x = x0;
	*y = y0;
	return a;
}



double fast_pow(double base, int exp){
	double result = 1.0;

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
	if (ext_gcd(a, n) != 1) return 1;

	return

}
