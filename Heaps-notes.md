# Binary Heap — Notes

## 1. Complete Binary Tree

A binary tree in which every level is filled perfectly, except possibly the last.
Nodes in the unfilled final level must be packed as far left as possible
(i.e., the left child is filled before the right child of every parent).

## 2. Binary Heap

A **complete binary tree** in which every parent satisfies the heap property:

- **Min heap**: parent ≤ both children (root is the smallest element).
- **Max heap**: parent ≥ both children (root is the largest element).

> There is **no ordering guarantee between siblings** — the only guarantee is
> that both children are larger (min heap) than their parent.

### Core idea of the two repair operations

- **Insert**: place the new node at the next free slot (last level, leftmost),
then **heapifyUp** — swap with the parent while the heap property is violated.
Only the new node can violate the property, so bubbling up is sufficient.
- **Delete root (extract min/max)**: move the **last** node into the root
(restores completeness), then **heapifyDown** — repeatedly swap with the
**smaller** of the two children until the property holds. Swapping with the
smaller child is required: the other child could still be smaller than the
parent, which would leave a violation.

### Heapify (build heap from an arbitrary array)

Start from the **first non-leaf node** (`size/2 - 1`, 0-based) down to the root,
calling `heapifyDown` on each. Leaves need no work — a leaf cannot violate the
heap property. Total cost: **O(N)** (bottom-up), versus O(N log N) for
repeated insertion.

## 3. Guarantees vs. Non-guarantees (min heap)

| Guaranteed | Not guaranteed |
| --- | --- |
| Every parent ≤ its children | The tree is **not sorted** |
| Root = minimum of the whole tree | No fixed position for the 2nd smallest, etc. |

## 4. Complexity Comparison (worst case)

| Operation | Sorted array | Binary heap |
| --- | --- | --- |
| Insert | O(N) | O(log N) |
| Delete (root) | O(N) | O(log N) |
| Find min/max | O(1) | O(1) |
| k-th smallest | O(1) | O(k log N) |
| Search arbitrary key | O(log N) | O(N) |

## 5. Array Representation

**0-based indexing**

- Parent of `i` = `(i - 1) / 2`
- Left child = `2i + 1`, right child = `2i + 2`
- Leaves start at index `n / 2` (floor); count = `ceil(n / 2)`
- Internal nodes = `floor(n / 2)`; last internal node = `n / 2 - 1`
- Height = `floor(log2(n))`

**1-based indexing**

- Parent of `i` = `i / 2`
- Left child = `2i`, right child = `2i + 1`
- Leaves start at index `n / 2 + 1`; internal nodes = `n / 2`

## 6. Common Problems

- **Validate a heap**: traverse from the root; the root decides min- or max-heap.
If the chosen property holds for the entire traversal, it is a valid heap of
that type; otherwise it is neither.
- **Build**:
- From a sorted array → O(N) (already satisfies the property).
- From an unsorted array → bottom-up heapify O(N) (preferred) or repeated
insertion O(N log N).
- **Delete**: root (extract min/max) or arbitrary node (replace with last node,
then heapifyUp *or* heapifyDown depending on the new node's priority).
- **Update a key**: change the value, then repair upward if it decreased
(min heap) or downward if it increased.
- **Heap sort**: repeatedly extract the root into the freed tail slot —
in-place, O(N log N), not stable.