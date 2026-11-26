#include <stdio.h>
#include <stdint.h>
#include <assert.h>
// ui записывает все полиномы

#define ui uint16_t

#define ABOBA (ui)65536




static void print_poly(ui p){
    if (!p) {
        printf("0\n");
        return;
    }
    int first = 1;
    for (int i = 15; i >= 0; --i){
        if (!(p & (1u << i)))
            continue;
        if (!first)
            printf(" + ");
        if (i == 0) 
            printf("1");
        else if (i == 1)
            printf("x");
        else 
            printf("x^%d", i);
      first = 0;

    }
}

/**
 * @brief Вывод старшей степени полинома
 */
int degree(ui p){
    int d = -1;
    while(p){
        p >>= 1;
        ++d;
    }
    return d;
}


ui poly_add(ui a, ui b){
    return a ^ b;
}


ui poly_mod(ui a, ui b){
    if (b == 0)
        return ABOBA;
    int db = degree(b);

    while(a && degree(a) >= db){
        int shift = degree(a) - db; // 2
        a ^= b << shift;
    }
    return a;
}


int is_irreducible(ui p){
    if (degree(p) != 8){
        return 0;
    }

    for(ui d = 2; d < 32; ++d){
        if (poly_mod(p , d) == 0) return 0;
     }
    return 1;
}


ui poly_mul(ui a, ui b, ui mod){
    if (a >= 256 || b >= 256 || degree(mod) != 8){
        return ABOBA;
    }
    ui result = 0;
    while(b) {
        if (b & 1u)
            result ^= a;
        a <<= 1;
    
    if (a & 0x100) 
        a ^= mod;
    b >>= 1;
    }
    return result;
}


ui poly_pow(ui a, unsigned int power, ui mod){
    ui result = 1;
    while (power)
    {
       if (power & 1u) 
            result = poly_mul(result, a, mod);
        power >>= 1;
    if (power)
        a = poly_mul(a, a, mod);    
    }
    return result;
}



ui poly_inverse(ui a, ui mod){
    if (!a || a >= 256 || !is_irreducible(mod)){
        return ABOBA;
    }
    return poly_pow(a, 254, mod);
}



void find_all_modeles(void){
    unsigned count = 0;
    for (ui p = 0x100; p < 0x200; ++p){
        if (is_irreducible(p)){
            printf("%u. ", ++count);
            print_poly(p);
            printf(" (0x%03X)\n", (unsigned)p);
        }
    }
    printf("Всего : %u\n", count);
}


void show(const char * label, ui p){
    printf("%s", label);
    print_poly(p);
    putchar('\n');
}



int main(void){

    ui a = 0x57, b = 0x83, mod = 0x11B;

    show("A = ", a);
    show("B = ", b);
    show("M = ", mod);
    show("A + B = ", poly_add(a, b));
    show("A * B = mod M", poly_mul(a, b, mod));
    int inv = poly_inverse(a, mod);
    if (inv >= 0) {
        show("A^(-1) = ", (ui)inv);
        show("A * A^(-1) mod M = ", poly_mul(a, (ui)inv, mod));
    }

puts("\nВсе неприводимые модули:");
find_all_modeles();
return 0;


}



