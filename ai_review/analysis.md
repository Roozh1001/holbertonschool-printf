# AI-Assisted Review of printf: Analysis

Focus area: **Error Handling & Edge Cases**
Full article: https://medium.com/@roozh1001_44148/ai-assisted-code-review-of-a-printf-implementation-a-critical-analysis-02a16587c6f2

## 1. Focus area and why

C does not check that a format string matches its arguments, so a wrongly handled edge case gives no warning: the function may read the wrong argument or print garbage. The cases I examined: NULL format, trailing `%`, unknown specifiers, NULL string, `INT_MIN`, failed writes.

## 2. Prompt (sent unchanged)

> You are acting as a code reviewer for a C project, not as an author. I am submitting a complete implementation of printf (files: main.h, _printf.c, _putchar.c, print_numbers.c). Please review it and give feedback on the following areas:
>
> Code structure and readability
> Logical correctness
> Memory safety and low-level concerns (variadic arguments, pointer handling, buffering, ownership and lifetime)
> Edge cases and undefined behavior
> Efficiency and architectural decisions
>
> Constraints: do NOT rewrite the code, do NOT optimize it, and do NOT fix issues automatically or provide patched versions. Only describe problems, explain why they matter, and say how confident you are in each claim. If you are unsure about something, say so explicitly.

## 3. Summary of the AI's feedback

- Structure is easy to follow (`_printf` scans, `print_spec` dispatches, `print_numbers.c` isolates number printing).
- No memory-safety problems: no dynamic allocation, and `va_list` is passed by pointer so the reading position carries across calls.
- Failed writes are reported inconsistently: `_putchar` can return `-1`, which is added to the count, while the `%s` loop ignores the return value.
- Unsupported specifiers such as `%ld` can leave an argument unread and misalign later arguments.
- One `write` call per character costs one system call per character.
- General comments on naming and documentation.

## 4. My evaluation of each claim

| AI claim | Verdict | How I checked |
|---|---|---|
| Failed writes not propagated | Correct, useful | Ran with stdout closed (`./a.out >&-`); `_printf("Hi")` gives `-2` |
| `%ld` can misalign arguments | Correct, useful | Read the code: the argument is never consumed |
| One write per character is slow | Correct, outside my focus | Read the code |
| Naming/comment advice | Superficial | Generic, applies to almost any C file |

My own checks of edge cases:

- **Trailing `%`**: `_printf("100%")` prints `100` and returns `-1`. Output is written before the error is detected, so the caller cannot know how much was printed.
- **`INT_MIN`**: `-(unsigned int)n` casts before negating, and unsigned arithmetic is well defined, so there is no signed overflow. The reviewer correctly did not flag it. I ran it: `_printf("%d\n", INT_MIN)` prints `-2147483648` and returns `12`, as expected.
- **`%s` with NULL**: prints `(null)`, which is glibc behavior, not a guarantee of the C standard.

## 5. What the reviewer did not discuss

- **Trailing `%` design choice.** The reviewer did not say whether `_printf("100%")` should return `-1` (as now), or the number of characters already printed. Returning `-1` after partial output hides how much was written. I would keep `-1` for compatibility with glibc, but document the partial output.
- **NULL format.** My focus area includes a NULL format pointer, and the reviewer did not mention it. I tested `_printf(NULL)`: it returns `-1` without crashing, so the code already handles this case, but the review never covered it.
- **Zero value.** The reviewer also did not mention `_printf("%d\n", 0)`, a classic edge case for number printing. I tested it: it prints `0` and returns `2` (the digit plus the newline), which is correct.

I found no claim that was outright wrong. This is likely because the codebase is small and the prompt told the reviewer to state its uncertainty and not to rewrite anything.

## 6. Reflection

The AI was fast and good at telling me where to look, but it did not run the code and it blurred glibc behavior with what the standard guarantees. I used it as a first pass and a list of things to test, not as the final word.
