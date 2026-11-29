#include <stdio.h>
#include <stdint.h>
#include <math.h>


#define MAX_FACTORS 1000



typedef struct {
    int prime;
    unsigned power;
} Factor;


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


int factorize(int n, Factor *factors){
    int count = 0;
    for (int p = 2; p <= n / p; ++p){
        if (n % p != 0) continue;
    unsigned k = 0;
    while (n % p == 0)
    {
        n /= p;
        ++k;
    }
    
    factors[count++] = (Factor){p, k};
    }

    if (n > 1) 
        factors[count++] = (Factor){n, 1};
    
    if (count > MAX_FACTORS){
        printf("Слишком много простых делителей\n");
        return -1;
    }

    return count;

}
/**
 * Функция реализует функцию Мебиуса, но в случае ошибки возвращает -2
 * 
*/
int möbius(int n){
    Factor f[MAX_FACTORS];

    int m = factorize(n, f);
    if (m == -1){
        return -2;
    }

    for( int i = 0; i < m; ++i){
        if (f[i].power > 1)
            return 0;
    }

    return m % 2 ? -1 : 1 ;
}

/**
 * Функция возвращает количетсво различных делитилей для числа n
 */
int tau(int n){
    int d = 1;
    int count = 0;
    while(d * d < n){
        if (n % d == 0){
            count += 2;
        }
    ++d;
    }

    if (d * d == n){
        count +=1;
    }
    return count;
}


int phi(int n){
    int i = 1;
    int count = 0;
    for (i; i < n; ++i){
        if (gcd(n, i) == 1)
            count++;
    }

    return count;
}


int sigma(int n){
    int d = 1;
    int sum = 0;
    while(d * d < n){
        if (n % d == 0){
            sum += d;
            sum += n / d;
        }
    ++d;
    }

    if (d * d == n){
        sum +=n;
    }
    return sum;
}


int nü(int n){
    Factor f[MAX_FACTORS];

    return factorize(n, f);
}

/**
 * Функция Кармайкла: наименьшее положительное k, при котором
 * a^k = 1 (mod n) для всех a, взаимно простых с n.
 * Для n = 1 возвращает 1, для n < 1 или ошибки — -1.
 */
int carmichael(int n){
    if (n < 1) return -1;

    Factor f[MAX_FACTORS];
    int count = factorize(n, f);
    if (count < 0) return -1;

    int result = 1;
    for (int i = 0; i < count; ++i){
        int p = f[i].prime;
        unsigned k = f[i].power;

        /* Для p^k обычно lambda = p^(k-1) * (p-1). */
        int value = p - 1;
        for (unsigned j = 1; j < k; ++j){
            value *= p;
        }

        /* Исключение: lambda(2^k) = 2^(k-2) при k >= 3. */
        if (p == 2 && k >= 3) value /= 2;

        /* Объединяем значения для простых степеней через НОК. */
        result = (result / gcd(result, value)) * value;
    }

    return result;
}

/**
 * Функция Мангольдта: ln(p), если n = p^k для простого p, k >= 1;
 * иначе 0 (в том числе для n = 1). Для n < 1 или ошибки — NAN.
 */
double mangoldt(int n){
    if (n < 1) return NAN;

    Factor f[MAX_FACTORS];
    int count = factorize(n, f);
    if (count < 0) return NAN;

    return count == 1 ? log((double)f[0].prime) : 0.0;
}





int main(void){
    int n;
    Factor factors[MAX_FACTORS];

    printf("Введите натуральное число для факторизации:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    int count = factorize(n, factors);
    if (count < 0) return 1;
    printf("Разложение на простые множители: ");
    if (n == 1) printf("1");
    for (int i = 0; i < count; ++i){
        if (i > 0) printf(" * ");
        printf("%d^%u", factors[i].prime, factors[i].power);
    }
    printf("\n");

    printf("Введите натуральное число для функции Мебиуса:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Функция Мебиуса: %d\n", möbius(n));

    printf("Введите натуральное число для подсчета делителей:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Количество натуральных делителей: %d\n", tau(n));

    printf("Введите натуральное число для функции Эйлера:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Функция Эйлера: %d\n", phi(n));

    printf("Введите натуральное число для суммы делителей:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Сумма натуральных делителей: %d\n", sigma(n));

    printf("Введите натуральное число для подсчета различных простых делителей:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Количество различных простых делителей: %d\n", nü(n));

    printf("Введите натуральное число для функции Кармайкла:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Функция Кармайкла: %d\n", carmichael(n));

    printf("Введите натуральное число для функции Мангольдта:\n");
    if (scanf("%d", &n) != 1 || n < 1) return 1;
    printf("Функция Мангольдта: %f\n", mangoldt(n));

    return 0;
}

