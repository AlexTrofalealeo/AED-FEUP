# AED (Algoritmos e Estruturas de Dados) 2023/2024

> This repository contains the practical assignments for the **`Algorithms and Data Structures (AED)`** course in the **`Bachelor in Informatics and Computing Engineering (MEIC)`** at **`FEUP (Faculdade de Engenharia da Universidade do Porto)`**, academic year 2023/2024.

## Projects

### [P1 - Student Class Management System](./Projeto1)

A **C++ console application** for managing student enrollment, class schedules, and schedule change requests at a university. The system loads data from CSV files and provides an interactive menu for querying and modifying student/class information.

**Key concepts & technologies:**
- **Data structures**: `std::vector` for dynamic collections, `std::stack` for undo/redo of system changes, binary search (O(log n)) for student/class lookups
- **CSV parsing**: Reads students, classes, and schedules from structured data files
- **Schedule management**: Compatibility checking (no overlapping classes), class balancing (max 3 student difference between classes of same UC), schedule generation per student/class/UC
- **Request system**: Students can request class changes; system validates compatibility and balance before applying; all changes tracked in a stack for persistence
- **Sorting & queries**: Students by name/UP number, classes by UC code, schedules by weekday+hour; queries for students in class/UC/year
- **Complexity-aware implementation**: Functions annotated with time complexity (O(n), O(log n), O(n²))

---

### [P2 - Airline Route Management System](./Projeto2)

A **C++ graph-based application** for managing a global airline network (airports, airlines, flights) with advanced graph algorithms. Implements a templated `Graph<T>` class with vertices (airports with geo-coordinates) and weighted edges (flights with airline info).

**Key concepts & technologies:**
- **Graph representation**: Adjacency list with `Vertex<T>`, `Edge<T>`, `Airline<T>` template classes
- **Graph traversals**: DFS (recursive), BFS (queue-based), topological sort (Kahn's algorithm)
- **Advanced algorithms**:
  - **Longest path** (maxTrip): Recursive DFS with backtracking to find maximum stops between airports
  - **Articulation points**: Tarjan's algorithm (DFS with low/link numbers) to find essential airports whose removal disconnects the graph
  - **Shortest path / best flight options**: BFS-based multi-source multi-destination search for minimum-stop routes
  - **Reachability within k stops**: Recursive DFS collecting airports/cities/countries reachable in exactly k hops
- **Geospatial**: Haversine formula for great-circle distance between airport coordinates
- **Search & filtering**: Airports by code (O(n)), name, city, or nearest coordinates; airline filtering for flight creation
- **Statistics**: Top-k airports by traffic (in+out degree) using priority queue
- **Data loading**: Parses airports.csv, airlines.csv, flights.csv datasets

---
