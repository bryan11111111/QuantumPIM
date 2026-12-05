#include <stdio.h>
#include <math.h>

typedef unsigned long ulong;

int main(int argc, char** argv)
{
	float x = 0.12345;
	printf("%ld\n", (long)(x*pow(2, 32)));

	// 0.12345: 00110000001011100011000100110010001100110011010000110101
	// w/ long typecast: 530213728 : 11111100110100110101101100000
	// w/o long typecast: 4843621399236972544: 100001100111000000000000000000000000000000000000001000000000000

	// goal: convert the mantissa of 0.12345 to the exponent 13561587712603189

	printf("ull: %d\n", (char)sizeof(unsigned long long));
	printf("ul: %d\n", (char)sizeof(unsigned long));
	printf("ui: %d\n", (char)sizeof(unsigned int));
	
	return 0;
}