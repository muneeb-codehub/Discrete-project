# Discrete Mathematics Assignment

This repository contains C++ implementations for three discrete mathematics problems covering truth tables, set relations, and graph theory.

## Author
- **Name:** Muneeb Arif
- **Email:** muneebarif226@gmail.com
- **GitHub:** muneeb-codehub

---

## Question 1: Truth Table Generator (30 Marks)

### Description
A C++ program that takes any logical expression as input and generates its complete truth table. Supports the following logical operators:
- `^` - AND
- `v` - OR
- `~` - NOT
- `>` - Implies
- `<` - Bidirectional (Biconditional)

### File
`Q1D.cpp`

### How to Compile and Run
```bash
g++ Q1D.cpp -o Q1D
./Q1D
```

### Sample Input
```
Enter the expression with variables: A^B
```

### Expected Output
```
You can use the following expressions; 
v for OR
^ for AND
~ for NOT
> Implies
< Bidirectional
Enter the expression with variables: A^B
Truth Table for A^B
A B | Result
----|-------
F F | F
F T | F
T F | F
T T | T
```

### Another Sample Input
```
Enter the expression with variables: A>B
```

### Expected Output
```
A B | Result
----|-------
F F | T
F T | T
T F | F
T T | T
```

---

## Question 2: Set Relations Calculator (40 Marks)

### Description
A C++ program that takes two sets as input (each with at least 3 elements), computes their Cartesian product, and calculates the number of various types of relations including:
1. Total number of relations
2. Reflexive Relations
3. Symmetric Relations
4. Anti-Symmetric Relations
5. Both Reflexive and Symmetric Relations
6. Both Symmetric and Anti-symmetric Relations

### File
`Q2D.cpp`

### How to Compile and Run
```bash
g++ Q2D.cpp -o Q2D
./Q2D
```

### Sample Input
```
Enter the number of elements in Set 1 (at least 3): 3
Enter 3 elements for Set 1: 1 2 3
Enter the number of elements in Set 2 (at least 3): 3
Enter 3 elements for Set 2: 1 2 3
```

### Expected Output
```
Cartesian Product (Set1 x Set2):
(1, 1) (1, 2) (1, 3) (2, 1) (2, 2) (2, 3) (3, 1) (3, 2) (3, 3) 

1. Total number of relations: 512
2. Reflexive Relations: 64
3. Symmetric Relations: 64
4. Anti-Symmetric Relations: 8
5. Both Reflexive and Symmetric Relations: 8
6. Both Symmetric and Anti-symmetric Relations: 8
```

### Explanation
- **Total Relations:** 2^9 = 512 (9 pairs in cartesian product)
- **Reflexive:** Must include (1,1), (2,2), (3,3) - remaining 6 pairs can be chosen freely = 2^6 = 64
- **Symmetric:** Pairs can be chosen independently or with their symmetric counterpart
- **Anti-symmetric:** Cannot have both (a,b) and (b,a) unless a=b

---

## Question 3: Bipartite Graph Checker (40 Marks)

### Description
A C++ program that checks whether a given graph is bipartite using adjacency matrix representation. The implementation is generic and works for any number of vertices. If the graph is not bipartite, it displays the vertices that are causing conflicts.

### File
`Q3D.cpp`

### How to Compile and Run
```bash
g++ Q3D.cpp -o Q3D
./Q3D
```

### Sample Input (Bipartite Graph)
```
Enter the number of vertices: 4
Enter the number of edges: 4
Enter edges (format: vertex1 vertex2):
1 2
2 3
3 4
4 1
```

### Expected Output (Bipartite)
```
Adjacency Matrix:
    1 2 3 4
  +--------
1 | . X . X
2 | X . X .
3 | . X . X
4 | X . X .

Bipartite Graph: Yes
```

### Sample Input (Non-Bipartite Graph)
```
Enter the number of vertices: 3
Enter the number of edges: 3
Enter edges (format: vertex1 vertex2):
1 2
2 3
3 1
```

### Expected Output (Non-Bipartite)
```
Adjacency Matrix:
    1 2 3
  +------
1 | . X X
2 | X . X
3 | X X .

Bipartite Graph: No

Vertices causing conflict:
Vertices 1 and 3 have the same color (connected with same color)
```

### Algorithm
Uses BFS (Breadth-First Search) with 2-coloring approach:
1. Color the starting vertex with color 0
2. Color all adjacent vertices with color 1
3. Continue coloring neighbors with alternating colors
4. If a vertex needs to be colored but already has the same color as current vertex, graph is not bipartite
5. Track and display all conflicting vertex pairs

---

## Features

### Q1D.cpp
- ✅ Supports all required logical operators
- ✅ Handles multiple variables (A, B, C, etc.)
- ✅ Generates complete truth table
- ✅ Uses infix to postfix conversion for expression evaluation

### Q2D.cpp
- ✅ Input validation (minimum 3 elements per set)
- ✅ Computes Cartesian Product
- ✅ Calculates all 6 required relation types
- ✅ Mathematical formulas for counting relations

### Q3D.cpp
- ✅ Generic implementation using adjacency matrix
- ✅ Works for any graph size
- ✅ BFS-based bipartite checking
- ✅ Displays conflicting vertices when not bipartite
- ✅ Visual adjacency matrix display

---

## Requirements
- C++ Compiler (g++, clang++, or MSVC)
- C++ Standard: C++11 or higher

## Libraries Used
- `<iostream>` - Input/output operations
- `<vector>` - Dynamic arrays
- `<stack>` - Stack data structure (Q1)
- `<queue>` - Queue data structure (Q3)
- `<set>` - Set operations (Q2)
- `<algorithm>` - Standard algorithms (Q2)
- `<cmath>` - Mathematical functions (Q2)

---

## License
This project is for educational purposes as part of a Discrete Mathematics course assignment.

## Contact
For any questions or clarifications, please contact:
- **Email:** muneebarif226@gmail.com
- **GitHub:** [@muneeb-codehub](https://github.com/muneeb-codehub)
