#include <stdio.h>
#include <math.h>

/* Range of long long int: -2^63 .. 2^63 - 1 */
int main() {
	long long int min = (long long int) (pow(2,63)*-1);
	long long int max = (long long int) (pow(2,63) -1);
	printf("lowest number represented by long long int is %lld\n", min);
	printf("highest number represented by long long int is %lld\n", max);
	return 0;
}
