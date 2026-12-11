#include "main.h"

/**
 * check_prime - tests the divisors i, i + 1, ... of n
 * @n: the number
 * @i: the divisor to test
 *
 * Return: 1 if no divisor is found, 0 otherwise
 */
int check_prime(int n, int i)
{
	if (i > n / i)
		return (1);
	if (n % i == 0)
		return (0);
	return (check_prime(n, i + 1));
}

/**
 * is_prime_number - tells if n is a prime number
 * @n: the number
 *
 * Return: 1 if n is prime, 0 otherwise
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	return (check_prime(n, 2));
}
