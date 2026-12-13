import type { Visualizer } from "./types";
import { binarySearch, kadane, longestSubstringNoRepeat, prefixSum, slidingWindowMaxSum, twoPointersPairSum, twoSumHashmap, validPalindrome } from "./algorithms/arrays";
import { bubbleSort, insertionSort, mergeSort, quickSort } from "./algorithms/sorting";
import { nQueens, subsets } from "./algorithms/backtracking";
import { fastSlowPointers, nextGreaterElement, reverseLinkedList, validParentheses } from "./algorithms/linear";
import { bstInsert, heapPushPop, treeLevelOrder, treeTraversal, trieInsert } from "./algorithms/trees";
import { bfsGraph, dfsGraph, dijkstra, numberOfIslands } from "./algorithms/graphs";
import { climbingStairs, coinChange, lcs } from "./algorithms/dp";
import {
  dutchNationalFlag, editDistance, findMaxMin, kmp, knapsack01, largestRectangleHistogram, lis, mooreVoting, moveZeroes,
  reverseArray, rotateArray, rottenOranges, stockSpan, topologicalSort, towerOfHanoi, trappingRainWater, unionFind, uniquePaths,
} from "./algorithms/ftp";

const all: Visualizer[] = [
  kadane, prefixSum, validPalindrome, twoSumHashmap, twoPointersPairSum,
  slidingWindowMaxSum, longestSubstringNoRepeat, binarySearch,
  bubbleSort, insertionSort, mergeSort, quickSort,
  subsets, nQueens,
  reverseLinkedList, fastSlowPointers, validParentheses, nextGreaterElement,
  treeTraversal, treeLevelOrder, bstInsert, heapPushPop, trieInsert,
  bfsGraph, dfsGraph, numberOfIslands, dijkstra,
  climbingStairs, coinChange, lcs,
  // added for the FTP plan
  findMaxMin, reverseArray, rotateArray, moveZeroes, mooreVoting, dutchNationalFlag, trappingRainWater,
  stockSpan, largestRectangleHistogram, kmp, towerOfHanoi, rottenOranges, topologicalSort, unionFind,
  knapsack01, editDistance, lis, uniquePaths,
];

export const VISUALIZERS: Record<string, Visualizer> = Object.fromEntries(all.map((v) => [v.slug, v]));
export const VISUALIZER_LIST = all.map(({ slug, title, category, description }) => ({ slug, title, category, description }));
