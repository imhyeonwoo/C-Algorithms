# Adjacency List Construction (C) - Memory-Oriented Explanation

## Example Input
Edges:
- AB
- AC

Assume:
- A = 0
- B = 1
- C = 2

---

## 1. Data Structure

```c
typedef struct _node {
    int vertex;
    struct _node *next;
} node;
```

Each node:
- vertex: connected node
- next: pointer to next node

---

## 2. Initial State

```text
a[0] (A) -> NULL
a[1] (B) -> NULL
a[2] (C) -> NULL
```

---

## 3. Input: AB

### A -> B

- malloc node @1000
- vertex = 1 (B)
- next = NULL

```text
a[0] -> [1000]
```

### B -> A

- malloc node @2000
- vertex = 0 (A)
- next = NULL

```text
a[1] -> [2000]
```

---

## 4. Input: AC

### A -> C (Head Insertion)

- malloc node @3000
- vertex = 2 (C)
- next = previous head (1000)

```text
a[0] -> [3000] -> [1000]
```

### C -> A

- malloc node @4000
- vertex = 0 (A)
- next = NULL

```text
a[2] -> [4000]
```

---

## 5. Final Structure

```text
a[0] (A) -> C -> B
a[1] (B) -> A
a[2] (C) -> A
```

Memory view:

```text
[3000] vertex=2 -> [1000]
[1000] vertex=1 -> NULL

[2000] vertex=0 -> NULL
[4000] vertex=0 -> NULL
```

---

## 6. Key Concepts

### 1. Array `a[]`
- Stores head pointers of adjacency lists

### 2. malloc()
- Allocates nodes in heap
- Nodes persist after function ends

### 3. Head Insertion

```c
t->next = a[x];
a[x] = t;
```

- New node always inserted at front
- Order becomes reversed

---

## 7. Important Insight

Each edge creates **two nodes** (undirected graph):

- AB → A→B and B→A
- AC → A→C and C→A

Total nodes created: 4

---

## 8. Summary

```text
Initial:
A: NULL
B: NULL
C: NULL

After AB:
A: B
B: A

After AC:
A: C -> B
B: A
C: A
```
