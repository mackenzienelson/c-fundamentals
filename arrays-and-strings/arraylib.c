/*
 * arraylib.c — array and C-string utilities written from scratch
 *
 * Author: Mackenzie Nelson
 *
 * Small functions over int arrays and null-terminated strings, written
 * without the standard string library. They pay attention to the edges:
 * empty or negative sizes, reading past the end of a buffer, and integer
 * overflow in the prime check.
 */

#include "arraylib.h"
#include <stdbool.h>

/* ── Arrays ────────────────────────────────────────────────────────────── */

/* Writes the index of each match into results, left to right, and returns
 * the number of matches. Slots in results after the last match are untouched. */
unsigned int find_all_matches(int arr[], int size, int target, int results[])
{
    unsigned int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] == target) {
            results[count++] = i;
        }
    }
    return count;
}

unsigned int sum_positives(int arr[], int size)
{
    unsigned int sum = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > 0) {
            sum += (unsigned int)arr[i];
        }
    }
    return sum;
}

/* Trial division up to the square root. Testing `d <= n / d` instead of
 * `d * d <= n` keeps the check from overflowing for values near UINT_MAX. */
static bool is_prime(unsigned int n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;

    for (unsigned int d = 3; d <= n / d; d += 2) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

bool contains_prime(unsigned int arr[], int size)
{
    for (int i = 0; i < size; i++) {
        if (is_prime(arr[i])) {
            return true;
        }
    }
    return false;
}

/* True if every element is <= the one before it. Empty and one-element
 * arrays count as sorted. */
bool is_reverse_sorted(int arr[], int size)
{
    for (int i = 1; i < size; i++) {
        if (arr[i] > arr[i - 1]) {
            return false;
        }
    }
    return true;
}

/* Largest element, or 0 for an empty array. */
int find_max(int arr[], int size)
{
    if (size <= 0) {
        return 0;
    }

    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

/* ── Strings ───────────────────────────────────────────────────────────── */

/*
 * Length of the string, or -1 if it is longer than max_length. Reads at most
 * max_length + 1 characters (where the terminator has to be), so it never
 * runs off the end of a buffer that holds a string of the allowed size.
 */
int strlenm(char arr[], int max_length)
{
    for (int length = 0; length <= max_length; length++) {
        if (arr[length] == '\0') {
            return length;
        }
    }
    return -1;
}

static bool is_separator(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '-';
}

/* Counts runs of non-separator characters. */
unsigned int strcnt(char arr[])
{
    unsigned int count = 0;
    bool in_word = false;

    for (int i = 0; arr[i] != '\0'; i++) {
        if (is_separator(arr[i])) {
            in_word = false;
        } else if (!in_word) {
            in_word = true;
            count++;
        }
    }
    return count;
}

/* Index of the first `target`, or -1. Searching for '\0' finds the terminator,
 * i.e. returns the string's length. */
int strfind(char arr[], char target)
{
    for (int i = 0; ; i++) {
        if (arr[i] == target) {
            return i;
        }
        if (arr[i] == '\0') {
            return -1;
        }
    }
}
