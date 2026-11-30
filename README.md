# C Fundamentals

Three small C libraries covering core C topics: control flow, arrays and strings written without `<string.h>`, and structs, unions, and enums. Every lab passes its full course test suite and runs clean under Valgrind.

| Lab | Topic | Tests |
|---|---|---|
| [`basics/`](basics) | Arithmetic, conditionals, and character handling | 15/15 |
| [`arrays-and-strings/`](arrays-and-strings) | Array algorithms and C strings without `<string.h>` | 20/20 |
| [`structs-and-unions/`](structs-and-unions) | A grade-management system built on structs, unions, and enums | 22/22 |

## basics

`factorial`, `sum`, `num_factors`, `days_in_month`, `grade_scale`, `to_uppercase`, and others.

- `sum(n)` uses Gauss's formula `n(n+1)/2` instead of a loop, and handles negative `n` by symmetry.
- `num_factors(n)` counts divisors in pairs `(i, n/i)` up to √n, so it runs in O(√n) instead of O(n).
- `days_in_month` is a table lookup instead of a 12-branch `if` chain.

## arrays-and-strings

`find_all_matches`, `sum_positives`, `contains_prime`, `is_reverse_sorted`, `find_max`, plus string functions `strlenm` (length with an upper bound), `strcnt` (word count), and `strfind`.

- **Overflow-safe prime check.** Trial division tests `d <= n / d` instead of `d * d <= n`, so it can't overflow near `UINT_MAX`. It correctly identifies 4294967291, the largest 32-bit prime.
- **Bounded string reads.** `strlenm` reads at most `max + 1` characters, so a string that's too long can't cause a read past the end of its buffer.

## structs-and-unions

Students, courses, and grades, where each grade is either a percentage or a letter, stored as a tagged union:

```c
typedef struct {
    int  student_id;
    union { float percentage; letter_grade_t letter; } grade;
    bool is_percentage;   // which member of the union is in use
} grade_t;
```

- **Table-driven grading scale.** One table indexed by the `letter_grade_t` enum drives percentage → letter, letter → percentage, and letter → GPA. A `_Static_assert` makes sure the table has one entry per grade.
- Course enrollment with capacity limits, plus student averages, class averages, and top-student calculations. All structs are passed and returned by value.

## Building and Testing

```bash
make check      # builds every lab and runs its test driver
make valgrind   # runs every driver under Valgrind
```

Each folder has the implementation (`.c`), its documented API (`.h`, with examples for every function), and a test driver (`driver.c`).

## Acknowledgments

Completed for CMPSC 311 (Systems Programming) at Penn State. The headers and test drivers were provided by the course.
