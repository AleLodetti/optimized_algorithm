# CercaPercorso: Highway Electric Vehicle Route Planner

An algorithmic C application developed for the *Algorithms and Data Structures* course (*Algorithms and Principles of Computer Science*) at Politecnico di Milano.

---

## 1. Project Overview

The **CercaPercorso** project models and solves an optimal path planning problem along a linear, bidirectional highway network. 

The highway is represented as an ordered sequence of service stations, each located at a unique non-negative integer distance (in kilometers) from the origin (km 0). Every station maintains a fleet of electric vehicles, where each vehicle is defined by its maximum battery range (autonomy), expressed as a positive integer.

Given a start station and a destination station, the application computes the optimal route that minimizes the total number of intermediate stops (vehicle swaps). If multiple routes share the exact same minimum number of stops, a deterministic tie-breaking rule favoring stations closest to the origin is applied.

---

## 2. Project Objectives

* **Graph Abstraction:** Model a physical highway and dynamic vehicle reachabilities as a directed graph.
* **Optimal Path Finding:** Implement a breadth-first exploration strategy to compute the minimum-stop path between any two stations in both forward and backward travel directions.
* **Tie-Breaking Determinism:** Enforce a multi-criteria preference mechanism that prioritizes intermediate stations with smaller numerical distances when candidate paths of equal minimal length exist.
* **Resource Efficiency:** Manage dynamic memory allocation and retrieval using standard C libraries (`libc`) without external packages or multi-threading.

---

## 3. Data Structures & Architecture

The application relies on three core custom data structures:

1. **Highway Backbone (`struct stazione`):** A sorted doubly linked list of stations ordered by distance. This allows sequential traversal in both ascending and descending distance directions.
2. **Vehicle Fleet Hash Table (`struct hash_table`):** Each station contains a hash table with fixed bucket slots (`SLOT = 32`) and chaining via linked lists (`struct macchina`) to manage car additions, removals, and lookup in $O(1)$ average time. Each station tracks its maximum vehicle autonomy (`max_dist_auto`).
3. **Adjacency Reachability Graph (`struct nodo`):** Each station maintains a list of reachable stations (`ragg`). A station $A$ can directly reach station $B$ if and only if:
   $$| 	ext{dist}_A - 	ext{dist}_B | \le 	ext{max\_dist\_auto}_A$$

---

## 4. Supported Commands

Commands are processed sequentially from `stdin`, and responses are output line-by-line to `stdout`:

| Command | Arguments | Expected Output | Description |
| :--- | :--- | :--- | :--- |
| `aggiungi-stazione` | `distance num-cars car-1 ... car-n` | `aggiunta` / `non aggiunta` | Adds a new station at `distance` with initial vehicles. |
| `demolisci-stazione` | `distance` | `demolita` / `non demolita` | Removes the station located at `distance`. |
| `aggiungi-auto` | `station-distance car-range` | `aggiunta` / `non aggiunta` | Adds a car with specified autonomy to a station. |
| `rottama-auto` | `station-distance car-range` | `rottamata` / `non rottamata` | Removes a car with specified autonomy from a station. |
| `pianifica-percorso` | `start-station end-station` | Station distances / `nessun percorso` | Plans the minimum-stop path from start to arrival. |

---

## 5. Route Planning Algorithm & Tie-Breaking Rule

Path planning is performed using a modified **Breadth-First Search (BFS)** algorithm over the reachability graph.

### 5.1 Tie-Breaking Formalization
When multiple candidate paths yield the exact same minimum number of stops, the system deterministically selects the route that prioritizes stations closer to the highway origin (i.e., smaller numerical distance values) in its final stages.

Let two valid routes of equal minimum step-length $k$ be $R_1 = (s_0, s_1, \dots, s_k)$ and $R_2 = (s_0, t_1, \dots, t_k)$, where $s_0 = t_0 = 	ext{start}$ and $s_k = t_k = 	ext{destination}$. Route $R_1$ is strictly preferred over $R_2$ if at the last intermediate step $i$ where $s_i 
eq t_i$ (working backwards from the destination), $s_i < t_i$.

### 5.2 BFS Traversal Dynamics
1. **Queue Processing:** The starting station is enqueued into a custom queue structure.
2. **State Updates:**
   * If a reachable station $v$ has not been visited (`index == 1`), its step count is set to $u.	ext{count} + 1$, its parent pointer (`order`) is set to $u$, and it is enqueued.
   * If $v$ has already been reached in the same number of steps ($u.	ext{count} + 1 == v.	ext{count}$), the tie-breaking condition checks whether $u.	ext{dist} \le v.	ext{order}.	ext{dist}$. If true, the parent pointer is updated to $u$.
3. **Path Reconstruction:** Once the arrival station is reached, the route is reconstructed by pushing parent references onto a stack and popping them to print the sequence in travel order.
4. **State Reset:** Node visit flags are restored after each path query (`pulisci()`).

---

## 6. Algorithmic Complexity

Let $N$ be the total number of stations, $C$ be the average number of vehicles per station, and $E$ be the total number of reachability edges ($E \le N^2$).

| Operation | Time Complexity | Space Complexity | Notes |
| :--- | :--- | :--- | :--- |
| `aggiungi-stazione` | $O(N + C)$ | $O(C + 	ext{deg}(v))$ | Locates insertion point in list ($O(N)$), builds vehicle hash table ($O(C)$), links reachability edges. |
| `demolisci-stazione` | $O(N + E_v)$ | $O(1)$ auxiliary | Traverses list to remove station node ($O(N)$) and unlinks reachability references. |
| `aggiungi-auto` | $O(N + C)$ worst / $O(1)$ avg | $O(1)$ | Hash insertion ($O(1)$ avg). If max range increases, recalculates reachability ($O(N)$). |
| `rottama-auto` | $O(N + C)$ | $O(1)$ | Hash lookup and removal ($O(1)$ avg). If max range decreases, scans hash buckets ($O(C)$) and adjusts reachability. |
| `pianifica-percorso` | $O(N + E)$ | $O(N)$ | Breadth-First Search traversing reachability graph with path reconstruction stack ($O(N)$ memory). |

### Complexity Summary
* **Overall Time Complexity:** Path planning runs in $O(N + E)$ time, where $E = O(N^2)$ in dense reachability scenarios. Dynamic updates execute within $O(N + C)$ time.
* **Overall Space Complexity:** $O(N \cdot C + E)$ to store all stations, fleet records in hash tables, and explicit graph adjacency edges.

---

## 7. Compilation and Execution

To compile the project using standard C11 flags:

```bash
gcc -Wall -Werror -O3 -std=c11 provaFinale.c -o cerca_percorso
```

To run the program with an input test file:

```bash
./cerca_percorso < test_input.txt
```
