# AI-Assisted Code Review of a `printf` Implementation: A Critical Analysis

## 1. Introduction

With a teammate, I wrote a version of `printf` in C for Holberton School. It's about 135 lines across four files (`main.h`, `_printf.c`, `_putchar.c`, and `print_numbers.c`) and handles `%c`, `%s`, `%%`, `%d`, and `%i`.

After we finished, I gave the whole codebase to Claude (Sonnet 5.5, by Anthropic) and asked it to act as a code reviewer. I set a few rules: no rewriting, no optimizing, no automatic fixes, and no changes to the code. I wanted to see how well an AI handles low-level C and where it falls short.

## 2. Focus Area

I chose **Error Handling & Edge Cases**.

A `printf` takes a format string and a list of arguments, and C doesn't check that the two match. If an edge case is handled incorrectly, nothing warns you: the function might read the wrong argument or print garbage. NULL formats, a trailing `%`, unknown specifiers, NULL strings, `INT_MIN`, and failed writes all fall into this area. These are also the kinds of cases where undefined behavior can hide, which made them useful for evaluating a reviewer.

## 3. AI Prompt

This is the exact prompt I sent, unchanged:

You are acting as a code reviewer for a C project, not as an author. I am submitting a complete implementation of printf (files: main.h, _printf.c, _putchar.c, print_numbers.c). Please review it and give feedback on the following areas:

Code structure and readability
Logical correctness
Memory safety and low-level concerns (variadic arguments, pointer handling, buffering, ownership and lifetime)
Edge cases and undefined behavior
Efficiency and architectural decisions

Constraints: do NOT rewrite the code, do NOT optimize it, and do NOT fix issues automatically or provide patched versions. Only describe problems, explain why they matter, and say how confident you are in each claim. If you are unsure about something, say so explicitly.

*(The four source files were pasted after this text, each under its file name.)*

## 4. Summary of AI Feedback

The reviewer found the structure easy to follow: `_printf` handles the scanning, `print_spec` chooses the handler, and `print_numbers.c` isolates number printing. It saw no memory-safety problems, noting that the code uses no dynamic allocation and that passing `va_list` by pointer carries the reading position across calls. Its main concerns were about error handling. It pointed out that failed writes are not reported consistently: `_putchar` can return `-1`, which gets added to the character count, while the `%s` loop ignores the return value. It also warned that unsupported specifiers, such as length modifiers like `%ld`, can leave an argument unread and misalign later arguments. On efficiency, it noted that writing one character per `write` call is simple but costs a system call per character. It also made a few general comments about naming and documentation.

## 5. Critical Evaluation

I didn't trust any claim until I checked it against the code or ran it. Where I'm unsure, I say so.

**A failed write.** `_putchar` returns whatever `write` returns, so it returns `-1` on failure. `_printf` then adds that value to `count` as if it represented a character. You can test this by closing stdout:

```
./a.out >&-
```

With `_printf("Hi")`, both writes fail, so `count` ends up at `-2`. The real `printf` also returns a negative value on error, but our return value looks like a character count when it isn't one. The `%s` loop is worse because it ignores the return value completely. The reviewer was right about this.

**A trailing `%`.** With this call:

```
int r = _printf("100%");
```

the function prints `100` and returns `-1`. The output was already written before the error was found, so the caller knows something failed but not how much was printed. It's not a crash, but it raises a design question that the reviewer didn't fully explore.

**`INT_MIN`.** This line looked suspicious to me at first:

```
num = -(unsigned int)n;
```

But the cast to `unsigned` happens before the negation, and unsigned arithmetic is well defined. Writing `-n` on `INT_MIN` would cause signed overflow, but this isn't that. I ran `_printf("%d\n", INT_MIN);` and it prints `-2147483648` and returns `12`, as expected. The reviewer didn't flag this line, which was the right call.

**`%s` with `NULL`.** `_printf("%s\n", NULL);` prints `(null)`. That's what glibc does, but the C standard doesn't promise it. So our implementation follows a common behavior without a standard guarantee.

**`%ld`.** We don't support length modifiers. With `_printf("%ld\n", 5L)`, `print_spec` sees `l` as an unknown specifier, prints `%l`, and doesn't read the argument. Then `d` is printed like a normal character, so the output is `%ld`. If another `%d` comes later, it may read the argument intended for the earlier conversion, causing undefined behavior. The reviewer raised this risk, and I agree with it.

**What the reviewer did not discuss.** The reviewer never said what `_printf("100%")` should return: `-1` as it does now, or the number of characters already printed. Returning `-1` after partial output hides how much was written. I would keep `-1` for compatibility with glibc, but document the partial output. My focus area also includes a NULL format pointer, which the review never mentioned. I tested `_printf(NULL)`: it returns `-1` without crashing. The review also skipped `_printf("%d\n", 0)`, a classic edge case for number printing. It prints `0` and returns `2` (the digit plus the newline), which is correct.

**How I'd grade the AI's feedback:**

- **Failed writes are not propagated:** Correct and useful. I confirmed this by closing stdout and reading the code.
- **Unsupported modifiers like `%ld` can misalign arguments:** Correct and useful. The cause is that the argument is never consumed.
- **One write per character is slow:** Correct, but outside my focus area.
- **General advice about naming and comments:** Superficial. It could apply to almost any C file.

I found no claim that was outright wrong or unsafe. I think that's partly because the codebase is small and the prompt explicitly told the reviewer to state its uncertainty and not to rewrite anything. With a larger codebase, I'd expect more mistakes.

I reviewed the areas outside my focus more briefly. The split between scanning, dispatching and number printing is clear, and I agree with the reviewer's reading of the structure. On efficiency, the claim about one system call per character is accurate. A buffer would reduce the calls, but I didn't measure the performance.

## 6. Reflection on AI as a Reviewer

**Strengths.** The reviewer was fast and found real issues: write-error handling and unsupported modifiers. It also stated its confidence, which helped me decide where to spend time checking.

**Limitations.** It was good at telling me where to look, but weaker at explaining what the standard guarantees. Whether `(null)` is "correct" depends on whether you mean glibc behavior or the C standard, and that difference is easy to miss. The reviewer did not run the code, so its claims about behavior needed to be checked through testing.

**Risks.** In low-level code, a confident but wrong suggestion can cause real bugs. For example, suggesting a `malloc` buffer without explaining who frees it, or proposing an optimization that changes behavior. Asking the reviewer to describe problems without fixing them helped keep this risk low in my case.

## 7. Conclusion

I'd use AI as a first pass on systems code, mainly to get a list of things to test. I wouldn't trust it as the final word on undefined behavior, lifetimes, or what the standard guarantees. In this project, the most useful result wasn't any single piece of feedback; it was having to check every claim myself.
