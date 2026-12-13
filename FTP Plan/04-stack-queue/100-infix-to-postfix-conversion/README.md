---
title: "Infix to postfix conversion"
number: 100
slug: 100-infix-to-postfix-conversion
level: Intermediate
difficulty: Medium
patterns: [stack, expression-parsing]
link: https://www.geeksforgeeks.org/problems/infix-to-postfix-1587115620/1
---

## Problem

Convert an infix expression (operands are single letters/digits, operators `+ - * / ^`,
parentheses allowed) into postfix notation. Precedence is `^` > `* /` > `+ -`. `^` is
right-associative, and the others are left-associative.

## Example

```text
Input:  a*(b+c)-d
Output: abc+*d-

Input:  a+b*(c^d-e)^(f+g*h)-i
Output: abcd^e-fgh*+^*+i-
```

## Approach

This is the **Shunting-yard** algorithm. Operands appear in the output in the same order as in the input.
Only operators get reordered, so they wait on a stack until it is safe to emit them. An operator on
the stack must be emitted before a new operator if it binds tighter (higher precedence), or binds
equally and is left-associative. Parentheses act as a fence.

1. Operand → append to the output.
2. `(` → push.
3. `)` → pop to the output until `(`, then discard the `(`.
4. Operator `op` → while the top has higher precedence than `op`, or equal precedence and `op` is
   left-associative, pop it to the output. Then push `op`.
5. At the end, pop all remaining operators to the output.

## Dry Run

`a*(b+c)-d`

| char | action | stack | output |
|---|---|---|---|
| a | output | | a |
| * | push | * | a |
| ( | push | * ( | a |
| b | output | * ( | ab |
| + | top is `(`, push | * ( + | ab |
| c | output | * ( + | abc |
| ) | pop until `(` | * | abc+ |
| - | `*` ≥ `-`, pop it, push `-` | - | abc+* |
| d | output | - | abc+*d |
| end | flush | | abc+*d- |

## Complexity

- **Time:** O(n), since each operator is pushed and popped once.
- **Space:** O(n) for the stack and the output.

## Edge Cases

- `a^b^c` → `abc^^` (right-associative, so an equal `^` is **not** popped).
- Nested parentheses `((a))` → `a`.
- No operators → the output equals the input without parentheses.
- Multi-character operands need tokenizing and a separator in the output.

## Tips & Tricks

- Give `(` the lowest precedence (0) so no operator ever pops it. Only `)` does.
- Remember the rule as "pop while the stack top is *stronger*, or *equally strong and left-assoc*".
- The most common bug is treating `^` as left-associative.
- Prefix conversion: reverse the input, swap `(`/`)`, convert (with the associativity rule flipped), then reverse the output.

## Interview Follow-ups

- Evaluate the infix expression directly with two stacks (#106).
- Infix to prefix conversion.
- Postfix to infix (stack of strings, add parentheses).
- Handle unary minus and multi-digit numbers.
