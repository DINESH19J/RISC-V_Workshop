#include <stdio.h>
#include <math.h>

/* Highest value of unsigned long long int: 2^64 - 1 */
int main() {
	unsigned long long int max = (unsigned long long int) (pow(2,64) -1);
	printf("highest number represented by unsigned long long int is %llu\n", max);
	return 0;
}
