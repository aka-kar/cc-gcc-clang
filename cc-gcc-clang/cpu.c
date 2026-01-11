#include <stdio.h>
#include <time.h>
//#include <stdbool.h>

void cpu_test(void) {
    volatile long count = 0;
    for (long n = 2; n < 2000000; n++) {
        int prime = 1;
        for (long i = 2; i * i <= n; i++) {
            if (n % i == 0) {
	            //printf("%ld",count);
	            prime = 0; break;
            }
        }
        count += prime;
    }
}

// #define MAX 200000
// 
// void cpu_test(void) {
// 
//      bool isPrime[MAX + 1];
// 
//     // Assume all numbers are prime
//     for (volatile long i = 0; i <= MAX; i++)
//         isPrime[i] = true;
// 
//     isPrime[0] = isPrime[1] = false;
// 
//     // Sieve algorithm
//     for (int i = 2; i * i <= MAX; i++) {
//         if (isPrime[i]) {
//             for (int j = i * i; j <= MAX; j += i) {
//                 isPrime[j] = false;
//             }
//         }
//     }
// 
//     // Print primes
//     //printf("Prime numbers up to %d:\n", MAX);
//     for (int i = 2; i <= MAX; i++) {
// 		isPrime[i];
//         // if (isPrime[i])
//         //     printf("%d ", i);
//     }
// }



int main(void) {
    clock_t t0 = clock();

	cpu_test();
	
    clock_t t1 = clock();
    double elapsed = (double)(t1 - t0) / CLOCKS_PER_SEC;

    printf("Elapsed time: %f seconds\n", elapsed);
    return 0;
}
