---
title: "Expression evaluation (infix with precedence)"
number: 106
slug: 106-expression-evaluation
level: Advanced
difficulty: Hard
patterns: [stack, expression-parsing]
link: https://leetcode.com/problems/basic-calculator-ii/
---

## Problem

Evaluate an infix arithmetic expression string containing non-negative integers (multi-digit),
`+ - * /`, parentheses and spaces. Respect normal precedence (`* /` before `+ -`) and left
associativity. Integer division truncates toward zero. A leading or post-`(` unary minus is allowed.

(The LeetCode link is the version without parentheses. This solution handles both.)

## Example

```text
Input: "2*(3+4)-10/2"    Output: 9
Input: " 3+5 / 2 "       Output: 5
Input: "-(2+3)*4"        Output: -20
```

## Approach

This combines #100 (Shunting-yard) and #99 (postfix evaluation) in a single pass. Instead of
writing operators to an output string, **apply** them straight away to a value stack. An operator
on the stack is applied as soon as a new operator with **lower or equal** precedence arrives,
because by then both of its operands are known and nothing can bind tighter to them.

1. Two stacks: `vals` (numbers) and `ops` (operators and `(`).
2. Digit → read the full number and push it to `vals`.
3. `(` → push. `)` → apply operators until `(`, then pop the `(`.
4. Operator `op` → if an operand was expected (start, or after `(`/operator) and `op` is `-`, push `0` (unary minus).
   While `prec(ops.top()) >= prec(op)`, apply the top. Then push `op`.
5. End → apply all remaining operators. The answer is `vals.top()`.

`apply`: pop `b`, pop `a`, pop `op`, push `a op b`.

## Dry Run

`"2*(3+4)-10/2"`

| token | action | vals | ops |
|---|---|---|---|
| 2 | push | [2] | [] |
| * | push | [2] | [*] |
| ( | push | [2] | [*, (] |
| 3, +, 4 | push, push, push | [2, 3, 4] | [*, (, +] |
| ) | apply + → 7, pop ( | [2, 7] | [*] |
| - | `*` ≥ `-`: apply → 14, push - | [14] | [-] |
| 10, /, 2 | `/` > `-` so just push | [14, 10, 2] | [-, /] |
| end | apply / → 5, apply - → 9 | [9] | [] |

## Complexity

- **Time:** O(n). Every character is read once, and every operator is pushed and applied once.
- **Space:** O(n) for the two stacks.

## Edge Cases

- Spaces anywhere: skip them.
- Multi-digit numbers: accumulate digits (and step the index back once).
- `10-2-3 = 5`: the `>=` precedence check gives left associativity.
- Unary minus right after a binary operator (`2*-3`) is **not** handled by the `push 0` trick. That needs a dedicated unary operator.
- Overflow on large intermediate products: use `long long`.

## Tips & Tricks

- Remember it as "Shunting-yard, but evaluate instead of output".
- Without parentheses (LeetCode 227) there is an O(1)-stack trick: keep `last` term, and add it to the result on `+`/`-`.
- Precedence check: `>=` for left-assoc operators. Use `>` for a right-assoc `^`.
- Bug magnets: number parsing index (`i--`), pop order `a op b`, and forgetting to flush at the end.

## Interview Follow-ups

- Basic Calculator I (LeetCode 224): only `+ - ( )`, solvable with a sign stack.
- Basic Calculator III (LeetCode 772): `+ - * /` with parentheses, which is this problem.
- Add `^` (right-assoc), variables, or functions like `max(a,b)`.
- Build an expression tree and evaluate it recursively (recursive descent parser).
