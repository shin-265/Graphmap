# GraphMap: Dynamic City Routing with Dijkstra's Algorithm

A city navigation system built around a customized Dijkstra's algorithm,
with two complementary deliverables:

1. **`graphmap.cpp`** — the C++ console application
2. **`visualizer.html`** — a standalone, animated web visualizer that
   demonstrates the same algorithm visually, so you (or anyone reviewing
   the project) can *watch* Dijkstra explore the graph node by node.

---

## 1. C++ Console App (`graphmap.cpp`)

### Build & run
```bash
g++ -std=c++17 -O2 -o graphmap graphmap.cpp
./graphmap
```

### What it implements
- **Dynamic adjacency list** built on a `unordered_map<string,int>`
  (HashMap) for city-to-index mapping — cities can be added at any time
  without pre-sizing the graph.
- **Dijkstra's algorithm** using a `priority_queue` min-heap for
  `O((V + E) log V)` shortest-path computation.
- **BFS-style relaxation/tracking layer**: as each node is finalized, its
  neighbors are examined and distances relaxed, with predecessor pointers
  recorded so any shortest path can be reconstructed end to end.
- **Interactive console menu** for real-time queries:
  1. Add a city
  2. Add a road (bidirectional, weighted edge) between two cities
  3. Find shortest paths from one city to **all** other cities
  4. Find the shortest path between **two specific** cities
  5. Print the current graph structure
  6. Load a small demo dataset (9 roads across 7 East Coast cities)

### Example session
```
Choice: 6
  [ok] Demo dataset loaded (9 roads, multiple cities).

Choice: 4
Enter source city: New York
Enter destination city: Buffalo

  Shortest path: New York -> Albany -> Buffalo
  Total distance: 445.00 miles
```

---

## 2. Web Visualizer (`visualizer.html`)

Open the file directly in any browser — no build step, no dependencies.

### What it shows
- Build the same road network interactively (add cities/roads, or load
  the demo network).
- Run Dijkstra's algorithm from a source city to either **one specific
  destination** or **all reachable cities**.
- Watch the algorithm animate in real time: explored edges pulse teal,
  the current node being finalized highlights amber, and once a path is
  found it locks in as a solid amber route line — mirroring how the
  C++ backend's min-heap relaxation actually proceeds, step by step.
- A force-directed layout automatically arranges new cities so the graph
  stays readable as it grows.
