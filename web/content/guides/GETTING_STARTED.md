---
title: Getting Started
summary: Never studied DSA before? Start here. Set up in 10 minutes, then follow the path one step at a time.
---

## What you're going to learn

**Data structures** are ways to organize data, like a list, a stack of plates or a family tree.
**Algorithms** are step-by-step recipes for solving problems with that data, like searching or sorting.

You don't need to be "good at math". You need **patience and one step a day**. Every expert started exactly where you are.

## Set up your computer

You'll write small C++ programs. Pick **one** option.

### Option A: no install (fastest)
Open an online C++ compiler such as [onlinegdb.com](https://www.onlinegdb.com/online_c++_compiler) or [programiz.com](https://www.programiz.com/cpp-programming/online-compiler/), set the language to **C++17**, paste the code, and press **Run**. That's all you need to begin.

### Option B: install on your computer (recommended later)

| Your computer | Run this once |
|---|---|
| **Mac** | Open Terminal and run `xcode-select --install` |
| **Windows** | Install [MSYS2](https://www.msys2.org/), then in the MSYS2 terminal run `pacman -S mingw-w64-ucrt-x86_64-gcc` |
| **Linux** | `sudo apt install g++` |

Then install [VS Code](https://code.visualstudio.com/) with the **C/C++** extension.

### Your first program
Save this as `hello.cpp`:

```cpp
#include <iostream>
using namespace std;

int main() {
    cout << "Hello, I'm learning DSA!" << endl;
    return 0;
}
```

Compile it and run it:

```text
g++ -std=c++17 hello.cpp -o hello
./hello
```

If you see the message, **you're ready**. 🎉

## How each lesson works

Every topic page has **5 steps** across the top: *Learn → Tips → Solve → Practice more → Check yourself*. Go left to right. The **Next step →** button at the bottom of each one takes you forward.

Every problem page is also split into numbered steps:

1. **Understand the problem.** Read it and look at the example.
2. **Watch it work.** Press ▶ Play on the animation, if there is one. Use ◀ ▶ to go one step at a time.
3. **Think it through.** Read the idea, then follow the dry-run table.
4. **Check complexity and edge cases.**
5. **Write the code yourself.** Try first, then open the solution to compare.
6. **Go further** (optional).

## How the learning path works

- The **Start Here** page always shows you **one next step**. Don't worry about the rest.
- When you finish a step, press **✓ Done · Next step** in the bar at the bottom of the page.
- Your progress is saved in this browser.

## A simple daily routine (45 minutes)

1. Start a 25-minute session in the 🌱 **Focus Garden** (turn on a calm sound if you like).
2. Do **one** step of the path.
3. Take a 5-minute break.
4. Use the remaining time to re-try yesterday's problem from memory.

## When you're stuck

- That's normal, and it's how learning happens. Give it **20 minutes**, then read **only the next section** of the explanation.
- Watch the animation slowly, one step at a time.
- Come back tomorrow. Problems that felt impossible often feel easy after some sleep.
