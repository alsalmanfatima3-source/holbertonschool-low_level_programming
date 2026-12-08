#include "main.h"

/**
 * _sqrt_helper - finds the natural square root recursively
 * @n: number to find the square root of
 * @guess: possible square root
 *
 * Return: square root or -1 if none exists
 */
int _sqrt_helper(int n, int guess)
{
	if (guess > n / guess)
		return (-1);

	if (guess * guess == n)
		return (guess);

	return (_sqrt_helper(n, guess + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: number to calculate the square root of
 *
 * Return: natural square root or -1 if none exists
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	if (n == 0)
		return (0);

	return (_sqrt_helper(n, 1));
}
