# Priority Queue in C

> Sources: GeeksforGeeks, 2024-05-24
> Raw: [2024-05-24-c-priority-queue.md](../../raw/data-structures/2024-05-24-c-priority-queue.md)
> Updated: 2026-12-21

## Overview

A priority queue is an abstract data type that behaves like a regular queue except that each element carries a priority: higher-priority elements are dequeued before lower-priority ones. That makes it useful whenever some tasks inherently take precedence over others. The most common backing structure is the binary heap.

## Representation

A binary heap is a complete binary tree where each node is smaller than its children (min-heap) or larger than its children (max-heap), which guarantees quick retrieval of the lowest or highest value. Priority queues can also be built on balanced trees or arrays, but the binary heap is the usual choice for efficiency. In C, the heap is typically stored in an array where array elements represent tree nodes:

```c
typedef struct {
    int items[MAX];
    int size;
} PriorityQueue;
```

## Core operations

- **Enqueue**: append the element at the end of the heap, then restore the heap property by comparing it with its parent and swapping while the property is violated, moving up until the correct position or the root is reached.
- **Dequeue (extract min/max)**: replace the root with the last element, reduce the size by one, then restore the heap property by comparing the new root with its children and swapping with the higher-priority child in a max-heap (the lower-priority child in a min-heap), continuing down to a leaf.
- **Peek**: return the root element without removing it.
- **Increase/decrease key**: locate the element, update its priority, then heapify up or down depending on the direction of the change and the heap type.

## C implementation

The accompanying program defines a `MAX` capacity, the `PriorityQueue` struct, a `swap` helper, `heapifyUp`, `enqueue`, `heapifyDown`, `dequeue`, `peek` and a `main` that exercises them. It enqueues 3, 2, 15, 5, 4 and 45, then dequeues once and peeks:

```
2 dequeued from queue
Top element is 3
```

The running code behaves as a min-heap: the smallest value comes out first.

## Complexity

- Time: O(log n), where n is the number of nodes.
- Space: O(n), where n is the number of elements in the priority queue.

## Applications

- Dijkstra's and Prim's algorithms for shortest paths and minimum spanning trees in graph theory.
- CPU scheduling in operating systems, where priority queues manage process scheduling.
- Bandwidth management in network routers, prioritizing packet transmission.
- Event simulation, managing events by their scheduled time.

## See Also

- [Dongle Arbitration: FIFO and EDF](../concurrency/dongle-arbitration.md)
- [Codexion](../concurrency/codexion.md)
