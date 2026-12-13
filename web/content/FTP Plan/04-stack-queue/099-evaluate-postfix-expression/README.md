---
title: "Evaluate postfix expression"
number: 99
slug: 099-evaluate-postfix-expression
level: Intermediate
difficulty: Medium
patterns: [stack, expression-parsing]
link: https://leetcode.com/problems/evaluate-reverse-polish-notation/
---

## Problem

Evaluate an arithmetic expression given in **postfix** (Reverse Polish) notation. The input is a
list of tokens. Each token is an integer (possibly negative or multi-digit) or one of `+ - * /`.
Division truncates toward zero. Return the integer result. The expression is guaranteed valid.

## Example

```text
Input:  ["2", "3", "1", "*", "+", "9", "-"]     (infix: 2 + 3*1 - 9)
Output: -4

Input:  ["4", "13", "5", "/", "+"]              (infix: 4 + 13/5)
Output: 6
```

## Approach

In postfix, an operator always applies to the **two most recent** unconsumed values, and its
result becomes a new value. "Most recent" means LIFO, so we use a stack. Postfix needs no
parentheses or precedence rules, and that is why compilers convert to it (#100).

1. For each token:
   - number → push it
   - operator → `b = pop()`, `a = pop()`, push `a op b`
2. Return the single remaining value.

The order matters: the **first** pop is the **right** operand (`a - b`, `a / b`).

## Dry Run

`["2","3","1","*","+","9","-"]`

| token | action | stack (bottom→top) |
|---|---|---|
| 2 | push | [2] |
| 3 | push | [2, 3] |
| 1 | push | [2, 3, 1] |
| * | 3 * 1 = 3 | [2, 3] |
| + | 2 + 3 = 5 | [5] |
| 9 | push | [5, 9] |
| - | 5 - 9 = -4 | [-4] |

## Complexity

- **Time:** O(n) over the tokens, with O(1) work per token.
- **Space:** O(n) for the stack in the worst case (all numbers first).

## Edge Cases

- Negative numbers like `"-3"`: a token is an operator only if it has length 1.
- Division truncation toward zero (`-6 / 4 = -1` in C++, which matches the spec).
- Intermediate overflow: use `long long`.
- A single number token → return it.

## Tips & Tricks

- Recognize it from "operators come *after* their operands", which means a value stack.
- Pop order bug: `a - b` vs `b - a`. Remember "first pop = right operand".
- For prefix (Polish) notation, scan **right to left** and the first pop is the *left* operand.
- Validate by checking the stack has exactly one element at the end (for malformed input).

## Interview Follow-ups

- Convert infix to postfix (#100), then evaluate. Or evaluate infix directly (#106).
- Evaluate a prefix expression.
- Build an expression tree from postfix (push nodes instead of values).
- Support exponent `^` and unary operators.
