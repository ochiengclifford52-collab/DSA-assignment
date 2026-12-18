# DSA Assignment: AVL Trees, BFS and DFS

This repository contains C++ implementations and algorithm notes for:
1. AVL tree insertion with automatic rebalancing.
2. Breadth-First Search (BFS).
3. Depth-First Search (DFS).

## Files
- `avl_insertion.cpp` — AVL insertion, height/balance-factor updates, and LL/RR/LR/RL rotations.
- `bfs_dfs.cpp` — BFS using a queue and DFS using recursion.
- `DSA_Algorithms.docx` — algorithms and flow diagrams.

## Compile and run
Use a C++11 (or newer) compiler:

```bash
g++ -std=c++11 avl_insertion.cpp -o avl
./avl

g++ -std=c++11 bfs_dfs.cpp -o graph_search
./graph_search
```

The graph program expects vertices labelled `0` through `V-1` and treats edges as undirected.
To use a directed graph, remove `graph[v].push_back(u);` from `bfs_dfs.cpp`.
