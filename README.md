# cis7
CIS7 - Discrete Structures\
Professor Gappy\
\
Title: Inland Empire Solar Marketing Route Optimizer\
Author: Jeffrey Holt\
Date: 12/9/2026\
\
This program solves the classic "Traveling Salesperson Problem (TSP)" for regional solar marketing campaigns across four Inland Empire cities in Southern California (**Riverside**, **Moreno Valley**, **Perris**, and **Hemet**).\
\
The program models city connections as a weighted, undirected complete graph and evaluates every possible round-trip permutation to identify the lowest-cost route starting and ending at a user-selected city.


## Features

* **Graph Visualizations**: View city-to-city travel weights as either a dynamically formatted ASCII **Adjacency Matrix** or an **Adjacency List**.
* **Brute-Force TSP Solver**: Evaluates all (N - 1)! round-trip permutations using `std::next_permutation` and displays step-by-step leg costs for every route variation.
* **Tie Detection**: Automatically tracks and displays all optimal routes if multiple paths share the exact same lowest total cost.
* **Dynamic Starting City**: Switch the starting and ending city at runtime between Riverside, Moreno Valley, Perris, and Hemet.

## City Distance Matrix
| **Riverside** | 0 | 16 | 24 | 33 |\
| **Moreno Valley** | 16 | 0 | 18 | 26 |\
| **Perris** | 24 | 18 | 0 | 30 |\
| **Hemet** | 33 | 26 | 30 | 0 |

## Getting Started

### Prerequisites

* A C++ compiler supporting **C++11** or later (`g++`, `clang++`, or MSVC).

### Compilation & Execution

1. Clone the repository or save the source code as `solar_marketing_route_optimizer.cpp`.
2. Compile the program using `g++`:
   ```bash\
   g++ -std=c++11 -O2 solar_marketing_route_optimizer.cpp -o solar_marketing_route_optimizer
3. Run the executable:
   ```bash\
   ./solar_marketing_route_optimizer
---
## Usage

Use the console menu to select your option:
```text\
===============================================================
   SOLAR MARKETING ROUTE OPTIMIZER (Start at: Riverside)
===============================================================
1. Display Adjacency Matrix
2. Display Adjacency List
3. Display Routes & Optimal Paths
4. Change Starting City (Current: Riverside)

Select an option (1-5): 3

### Sample Output (Option 3)

=== ROUND-TRIP VARIATIONS ===
Riverside -> Moreno Valley[16] -> Perris[18] -> Hemet[30] -> Riverside[33] | Total Cost: 97
Riverside -> Moreno Valley[16] -> Hemet[26] -> Perris[30] -> Riverside[24] | Total Cost: 96
Riverside -> Perris[24] -> Moreno Valley[18] -> Hemet[26] -> Riverside[33] | Total Cost: 101
Riverside -> Perris[24] -> Hemet[30] -> Moreno Valley[26] -> Riverside[16] | Total Cost: 96
Riverside -> Hemet[33] -> Moreno Valley[26] -> Perris[18] -> Riverside[24] | Total Cost: 101
Riverside -> Hemet[33] -> Perris[30] -> Moreno Valley[18] -> Riverside[16] | Total Cost: 97

=== LOWEST COST / SHORTEST ROUND TRIP(S) ===
Riverside -> Moreno Valley[16] -> Hemet[26] -> Perris[30] -> Riverside[24] | 96
Riverside -> Perris[24] -> Hemet[30] -> Moreno Valley[26] -> Riverside[16] | 96
---

### Code Structure

* ##`struct RouteResult`##: Stores the minimum discovered cost (`minCost`) alongside a 2D vector (`bestRoutes`) of all stop sequences achieving that minimum.\
* **`class RouteOptimizer`**: Encapsulates the city list, adjacency matrix, ASCII table renderer (`printMatrixRow`), graph display methods, and permutation solver (`findOptimalRoundTrips`).\
* **`main()`**: Initializes the 4-city dataset and manages the interactive menu loop and input stream validation.\
