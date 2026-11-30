/*
 * mylib.c — introductory C functions: arithmetic, conditionals, and chars
 *
 * Author: Mackenzie Nelson
 */

#include "mylib.h"
#include <stdbool.h>

float int_to_float(int input)
{
    return (float)input;
}

/* n! for n >= 0, or -1 for negative input. */
int factorial(int input)
{
    if (input < 0) {
        return -1;
    }

    int result = 1;
    for (int i = 2; i <= input; i++) {
        result *= i;
    }
    return result;
}

/* Sum of every integer between 0 and input, inclusive, in either direction.
 * Uses Gauss's formula n(n+1)/2 instead of a loop; for negative n the sum of
 * n..0 is just the negative of the sum 0..|n|. */
int sum(int input)
{
    long long n = input < 0 ? -(long long)input : input;
    long long total = n * (n + 1) / 2;
    return (int)(input < 0 ? -total : total);
}

/* 'A'-'F' on a 10-point scale, or 'X' outside [0, 100]. */
char grade_scale(float score)
{
    if (score < 0.0f || score > 100.0f) return 'X';
    if (score >= 90.0f) return 'A';
    if (score >= 80.0f) return 'B';
    if (score >= 70.0f) return 'C';
    if (score >= 60.0f) return 'D';
    return 'F';
}

bool is_even(int input)
{
    return input % 2 == 0;
}

/* Counts divisors in pairs (i, input / i) up to the square root, so the loop
 * runs about sqrt(n) times instead of n. A perfect square's root pairs with
 * itself and is counted once. Returns -1 for input <= 0. */
int num_factors(int input)
{
    if (input <= 0) {
        return -1;
    }

    int count = 0;
    for (int i = 1; i <= input / i; i++) {
        if (input % i == 0) {
            count += (i == input / i) ? 1 : 2;
        }
    }
    return count;
}

int max_of_three(int a, int b, int c)
{
    int max = a;
    if (b > max) max = b;
    if (c > max) max = c;
    return max;
}

/* Days in month 1-12 of 2025 (not a leap year), or -1 for an invalid month. */
int days_in_month(int month)
{
    static const int DAYS[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month < 1 || month > 12) {
        return -1;
    }
    return DAYS[month - 1];
}

/* Real (floating-point) division, or -1 when dividing by zero. */
float divide(int a, int b)
{
    if (b == 0) {
        return -1.0f;
    }
    return (float)a / (float)b;
}

/* 'a'-'z' -> 'A'-'Z'; anything else -> '0'. */
char to_uppercase(char input)
{
    if (input < 'a' || input > 'z') {
        return '0';
    }
    return (char)(input - 'a' + 'A');
}
