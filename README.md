# CercaPercorso: Highway Electric Vehicle Route Planner

An algorithmic C application developed for the *Algoritmi e principi dell'informatica* course (*Algorithms and Principles of Computer Science*) at Politecnico di Milano.

---

> [!IMPORTANT]
> ### Disclaimer & Project Benchmarks
> 
> * **Performance Benchmark:** In the official evaluation suite, the optimized final version of this project achieved an execution time of **0.221s** and a memory footprint of **40.7 MiB**. This comfortably exceeded the top evaluation threshold required for maximum honors (cum laude), which was set at **< 1.000s** for execution time and **< 70.0 MiB** for memory consumption.
> * **Codebase Notice:** The top-performing version originally relied on a **Red-Black Tree (RBT)** architecture to achieve logarithmic bounds on station indexing, dynamic graph updates, and route planning. Unfortunately, the source file containing the Red-Black Tree implementation was lost. The C source file provided in this repository represents an earlier, un-updated iteration of the codebase based on linear list structures (inefficient with high load).

---

## 1. Project Overview

The **CercaPercorso** project models and solves an optimal path planning problem along a linear, bidirectional highway network.

The highway is represented as an ordered sequence of service stations, each located at a unique non-negative integer distance (in kilometers) from the origin (km 0). Every station maintains a fleet of electric vehicles, where each vehicle is defined by its maximum battery range (autonomy), expressed as a positive integer.

Given a starting station and a destination station, the application computes the optimal route that minimizes the total number of intermediate stops (vehicle swaps). If multiple candidate routes share the exact same minimum number of stops, a deterministic tie-breaking rule favoring stations closer to the highway origin is applied.

---

## 2. Project Objectives

* **Highway Infrastructure Modeling:** Abstracting a physical highway network and dynamic vehicle range constraints into a structured graph model using pure standard C constructs.
* **Optimal Route Planning:** Planning the shortest path in terms of total stops between any two service stations along the highway, supporting both forward and backward travel directions.
* **Deterministic Tie-Breaking:** Guaranteeing a unique and deterministic route output when multiple minimum-stop paths exist, prioritizing intermediate stations situated closer to the highway origin.
* **Dynamic Fleet and Station Management:** Supporting real-time modification of the highway infrastructure, including station additions, station demolitions, vehicle additions, and vehicle scrapings, while keeping the network route-ready.
* **Resource-Constrained Optimization:** Fulfilling all functional requirements under strict operational constraints using exclusively standard C libraries (`libc`) without external dependencies or multi-threading.

---

## 3. Supported Commands

Commands are processed sequentially from standard input (`stdin`), and output responses are printed line-by-line to standard output (`stdout`):

| Command | Arguments | Expected Output | Description |
| :--- | :--- | :--- | :--- |
| `aggiungi-stazione` | `distance num-cars car-1 ... car-n` | `aggiunta` / `non aggiunta` | Adds a new station at the specified distance with an initial vehicle fleet. |
| `demolisci-stazione` | `distance` | `demolita` / `non demolita` | Removes the service station located at the given distance. |
| `aggiungi-auto` | `station-distance car-range` | `aggiunta` / `non aggiunta` | Adds a vehicle with the specified autonomy to an existing station. |
| `rottama-auto` | `station-distance car-range` | `rottamata` / `non rottamata` | Scrap/removes a vehicle with the specified autonomy from a station. |
| `pianifica-percorso` | `start-station end-station` | Station distances / `nessun percorso` | Computes and prints the optimal minimum-stop path from start to destination. |

---

## 4. Compilation and Execution

To compile the project using standard C11 flags:

```bash
gcc -Wall -Werror -O3 -std=c11 provaFinale.c -o cerca_percorso
