import { type Frame, type ListState, type Tone, type Visualizer, parseNums, parseNum, clampLen } from "../types";

const mkList = (vals: number[]) => {
  const nodes = vals.map((v, i) => ({ id: `n${i}`, value: v }));
  const next: Record<string, string | null> = {};
  nodes.forEach((n, i) => (next[n.id] = i + 1 < nodes.length ? nodes[i + 1].id : null));
  return { nodes, next };
};

export const reverseLinkedList: Visualizer = {
  slug: "reverse-linked-list",
  title: "Reverse a Linked List (iterative)",
  category: "Linked List",
  description: "Walk the list once, flipping each node's next pointer to point backwards.",
  code: [
    "ListNode* prev = nullptr; ListNode* cur = head;",
    "while (cur) {",
    "  ListNode* nxt = cur->next;  // save",
    "  cur->next = prev;           // flip",
    "  prev = cur;                 // advance prev",
    "  cur = nxt;                  // advance cur",
    "}",
    "return prev;  // new head",
  ],
  inputs: [{ key: "nums", label: "list values", type: "numbers", defaultValue: "1,2,3,4,5" }],
  generate: ({ nums }) => {
    const v = clampLen(parseNums(nums), 8);
    if (!v.length) throw new Error("Enter at least one value.");
    const { nodes, next } = mkList(v);
    const f: Frame[] = [];
    let prev: string | null = null, cur: string | null = nodes[0].id;
    const snap = (msg: string, line: number, nxt?: string | null, tones: Record<string, Tone> = {}): void => {
      const st: ListState = { nodes, next: { ...next }, pointers: { prev, cur, ...(nxt !== undefined ? { nxt } : {}) }, tones };
      f.push({ message: msg, line, list: st, vars: { prev: prev ? nodes.find((n) => n.id === prev)!.value : "null", cur: cur ? nodes.find((n) => n.id === cur)!.value : "null" } });
    };
    snap("prev = null, cur = head", 0);
    while (cur) {
      const nxt: string | null = next[cur];
      snap("Save nxt = cur->next so we don't lose the rest of the list", 2, nxt, { [cur]: "active" });
      next[cur] = prev;
      snap("Flip: cur->next = prev", 3, nxt, { [cur]: "found" });
      prev = cur; cur = nxt;
      snap("Advance prev and cur one step", 5, undefined, { [prev]: "done" });
    }
    const order: number[] = [];
    for (let p: string | null = prev; p; p = next[p]) order.push(nodes.find((n) => n.id === p)!.value as number);
    snap("cur is null → prev is the new head", 7);
    f[f.length - 1].result = order.join(" → ");
    return f;
  },
};

export const fastSlowPointers: Visualizer = {
  slug: "fast-slow-pointers",
  title: "Linked List Cycle — Floyd's Tortoise & Hare",
  category: "Linked List",
  description: "slow moves 1 step, fast moves 2. If there's a cycle, fast eventually laps slow.",
  code: [
    "ListNode *slow = head, *fast = head;",
    "while (fast && fast->next) {",
    "  slow = slow->next;",
    "  fast = fast->next->next;",
    "  if (slow == fast) return true;",
    "}",
    "return false;",
  ],
  inputs: [
    { key: "nums", label: "list values", type: "numbers", defaultValue: "3,2,0,-4,7,9" },
    { key: "pos", label: "tail links to (index, -1 none)", type: "number", defaultValue: "1" },
  ],
  generate: ({ nums, pos }) => {
    const v = clampLen(parseNums(nums), 8), P = parseNum(pos, -1);
    if (!v.length) throw new Error("Enter values.");
    const { nodes, next } = mkList(v);
    if (P >= 0 && P < nodes.length) next[nodes[nodes.length - 1].id] = nodes[P].id;
    const f: Frame[] = [];
    let slow: string | null = nodes[0].id, fast: string | null = nodes[0].id, step = 0;
    const snap = (msg: string, line: number, tones: Record<string, Tone> = {}) =>
      f.push({ message: msg, line, list: { nodes, next, pointers: { slow, fast }, tones }, vars: { step } });
    snap(P >= 0 ? `Tail connects back to index ${P} (a cycle).` : "No cycle in this list.", 0);
    while (fast && next[fast]) {
      slow = next[slow!]; fast = next[next[fast]!]; step++;
      snap("slow +1, fast +2", 3, { ...(slow ? { [slow]: "compare" } : {}), ...(fast ? { [fast]: "active" } : {}) });
      if (slow === fast) { snap("slow == fast → cycle detected!", 4, { [slow!]: "found" }); f[f.length - 1].result = "true (cycle)"; return f; }
    }
    snap("fast reached the end → no cycle", 6);
    f[f.length - 1].result = "false";
    return f;
  },
};

export const validParentheses: Visualizer = {
  slug: "valid-parentheses",
  title: "Valid Parentheses — Stack",
  category: "Stack & Queue",
  description: "Push openers; on a closer, the top of the stack must be its matching opener.",
  code: [
    "stack<char> st;",
    "for (char c : s) {",
    "  if (c == '(' || c == '[' || c == '{') st.push(c);",
    "  else {",
    "    if (st.empty() || st.top() != match(c)) return false;",
    "    st.pop();",
    "  }",
    "}",
    "return st.empty();",
  ],
  inputs: [{ key: "s", label: "s", type: "text", defaultValue: "{[()()]}" }],
  generate: ({ s }) => {
    const c = [...s.replace(/\s/g, "").slice(0, 24)];
    const pair: Record<string, string> = { ")": "(", "]": "[", "}": "{" };
    const st: string[] = [], f: Frame[] = [], done: Record<number, Tone> = {};
    for (let i = 0; i < c.length; i++) {
      const ch = c[i];
      if ("([{".includes(ch)) {
        st.push(ch); done[i] = "window";
        f.push({ message: `'${ch}' is an opener → push`, line: 2, arrays: [{ values: c, tones: { ...done, [i]: "active" }, pointers: { i } }], stacks: [{ label: "stack", items: [...st] }] });
      } else {
        const top = st[st.length - 1];
        if (top !== pair[ch]) {
          f.push({ message: st.length ? `'${ch}' needs '${pair[ch]}' but top is '${top}' → invalid` : `'${ch}' with an empty stack → invalid`, line: 4,
            arrays: [{ values: c, tones: { ...done, [i]: "warn" }, pointers: { i } }], stacks: [{ label: "stack", items: [...st], tones: { [st.length - 1]: "warn" } }], result: "false" });
          return f;
        }
        st.pop(); done[i] = "done";
        f.push({ message: `'${ch}' matches top '${top}' → pop`, line: 5, arrays: [{ values: c, tones: { ...done, [i]: "found" }, pointers: { i } }], stacks: [{ label: "stack", items: [...st] }] });
      }
    }
    const ok = st.length === 0;
    f.push({ message: ok ? "Input consumed and stack is empty → valid" : "Unclosed openers remain → invalid", line: 8, arrays: [{ values: c, tones: done }], stacks: [{ label: "stack", items: [...st] }], result: String(ok) });
    return f;
  },
};

export const nextGreaterElement: Visualizer = {
  slug: "next-greater-element",
  title: "Next Greater Element — Monotonic Stack",
  category: "Stack & Queue",
  description: "Keep a decreasing stack of indices still waiting for a bigger value. A new big value resolves them.",
  code: [
    "vector<int> ans(n, -1); stack<int> st; // indices",
    "for (int i = 0; i < n; i++) {",
    "  while (!st.empty() && a[st.top()] < a[i]) {",
    "    ans[st.top()] = a[i]; st.pop();",
    "  }",
    "  st.push(i);",
    "}",
  ],
  inputs: [{ key: "nums", label: "nums", type: "numbers", defaultValue: "2,1,2,4,3,1,5" }],
  generate: ({ nums }) => {
    const a = clampLen(parseNums(nums), 14);
    const ans: (number | string)[] = a.map(() => "?"), st: number[] = [], f: Frame[] = [];
    const stItems = () => st.map((k) => `${a[k]} (i${k})`);
    for (let i = 0; i < a.length; i++) {
      f.push({ message: `Look at a[${i}] = ${a[i]}`, line: 1, arrays: [{ label: "nums", values: a, tones: { [i]: "active" }, pointers: { i } }, { label: "answer", values: [...ans] }], stacks: [{ label: "stack (decreasing)", items: stItems() }] });
      while (st.length && a[st[st.length - 1]] < a[i]) {
        const k = st.pop()!; ans[k] = a[i];
        f.push({ message: `${a[k]} < ${a[i]} → next greater of index ${k} is ${a[i]}; pop`, line: 3,
          arrays: [{ label: "nums", values: a, tones: { [i]: "active", [k]: "found" }, pointers: { i } }, { label: "answer", values: [...ans], tones: { [k]: "found" } }], stacks: [{ label: "stack (decreasing)", items: stItems() }] });
      }
      st.push(i);
      f.push({ message: `Push index ${i}; it waits for something bigger`, line: 5, arrays: [{ label: "nums", values: a, tones: { [i]: "window" }, pointers: { i } }, { label: "answer", values: [...ans] }], stacks: [{ label: "stack (decreasing)", items: stItems(), tones: { [st.length - 1]: "active" } }] });
    }
    st.forEach((k) => (ans[k] = -1));
    f.push({ message: "Indices left on the stack have no greater element → -1", line: 0, arrays: [{ label: "nums", values: a }, { label: "answer", values: ans }], result: `[${ans.join(", ")}]` });
    return f;
  },
};
