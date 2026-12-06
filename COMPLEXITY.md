# COMPLEXITY — Build 06: Structures by Hand

## Measurement setup

These are **actual results from the included Build 06 benchmark** compiled and executed in this workspace on **Linux, GCC 14.2.0, C++20, CMake Release (`-O3`)** on December 6, 2026. They are **not** timings collected on the student's Windows/MSVC computer; rerun `build06_benchmark.exe` in Visual Studio 2022 Release mode if Windows-specific timings are required. Each cell is one wall-clock measurement, not a median; short operations can be close to timer noise. Values are in milliseconds.

The benchmark preserves the measured work: bulk inserts, pushes, removes, reads and dequeues with `_n` execute **n operations**; `find_tail`, `find_deep_key`, `remove_tail`, and `find_deepest` execute **one** operation on an n-node structure. Traversals visit all n nodes. The volatile guard prevents removal of the counted results. Key strings have seven digits. The normal tree is filled in a fixed shuffled order using RNG seed 267. *Sorted* uses sorted insertion. `std::vector` is used only by the external benchmark to create shuffled inputs; the four hand-built structures contain no STL containers.

## Predicted complexity and measured timings

The first three measurement columns use **n = 1,000, 10,000, 100,000**, except for the last two `SkillTree(sorted)` rows, which use **n = 1,000, 3,000, 6,000**. The smaller sorted sizes are deliberate: inserting 100,000 already-sorted nodes into an unbalanced BST would perform about five billion comparisons before the actual lookup benchmark.

| Operation | Predicted Big-O | First size (ms) | Second size (ms) | Third size (ms) |
|---|---|---:|---:|---:|
| `InventoryList::insert_front` | O(1) each / O(n) for n inserts | 0.0423 | 0.3958 | 4.3375 |
| `InventoryList::find_tail` | O(n) | 0.0034 | 0.0303 | 0.2486 |
| `InventoryList::traverse` | O(n) | 0.0013 | 0.0129 | 0.1301 |
| `InventoryList::remove_tail` | O(n) | 0.0054 | 0.0301 | 0.2728 |
| `InventoryList::size_n` | O(1) each / O(n) total | 0.0006 | 0.0055 | 0.1692 |
| `InventoryList::remove_head_n` | O(1) each / O(n) total | 0.0089 | 0.0896 | 0.9498 |
| `InventoryList::clear_n` | O(n) | 0.0080 | 0.0817 | 0.9180 |
| `ActionStack::push_n` | O(1) each / O(n) total | 0.0293 | 0.4495 | 3.6373 |
| `ActionStack::peek_n` | O(1) each / O(n) total | 0.0006 | 0.0054 | 0.0542 |
| `ActionStack::size_n` | O(1) each / O(n) total | 0.0006 | 0.0054 | 0.0542 |
| `ActionStack::pop_n` | O(1) each / O(n) total | 0.0131 | 0.1254 | 1.4319 |
| `ActionStack::undo_n` | O(n) | 0.0112 | 0.1144 | 1.5052 |
| `ActionStack::clear_n` | O(n) | 0.0080 | 0.0787 | 0.7621 |
| `TurnQueue::enqueue_n` | O(1) each / O(n) total | 0.0110 | 0.1120 | 1.1585 |
| `TurnQueue::front_n` | O(1) each / O(n) total | 0.0004 | 0.0028 | 0.0272 |
| `TurnQueue::size_n` | O(1) each / O(n) total | 0.0004 | 0.0028 | 0.0272 |
| `TurnQueue::dequeue_n` | O(1) each / O(n) total | 0.0160 | 0.2366 | 1.9372 |
| `TurnQueue::clear_n` | O(n) | 0.0080 | 0.0818 | 0.9568 |
| `SkillTree::insert_shuffled` | O(log n) expected each / O(n log n) total | 0.1424 | 2.0539 | 34.9905 |
| `SkillTree::find_deep_key` | O(log n) expected, O(n) worst | 0.0002 | 0.0004 | 0.0005 |
| `SkillTree::find_missing` | O(log n) expected, O(n) worst | 0.0001 | 0.0001 | 0.0003 |
| `SkillTree::duplicate_insert` | O(log n) expected, O(n) worst | 0.0002 | 0.0002 | 0.0003 |
| `SkillTree::size_n` | O(1) each / O(n) total | 0.0004 | 0.0028 | 0.0272 |
| `SkillTree::inorder_recursive` | O(n) | 0.0074 | 0.0930 | 1.4868 |
| `SkillTree::inorder_iterative` | O(n) | 0.0193 | 0.1861 | 2.6094 |
| `SkillTree::clear_n` | O(n) | 0.0180 | 0.1757 | 2.6899 |
| `SkillTree(sorted)::insert_n_sorted` | O(n) each worst / O(n²) total | 2.8438 | 26.2071 | 104.4236 |
| `SkillTree(sorted)::find_deepest` | O(n) | 0.0050 | 0.0157 | 0.0315 |

## Summary of public operations and predictions

| Operation | Big-O / behavior |
|---|---|
| `InventoryList::size` | O(1), cached count |
| `InventoryList::clear` | O(n), iterative deletion |
| `InventoryList::remove` at head | O(1), at arbitrary position O(n) |
| `ActionStack::size` | O(1) |
| `ActionStack::undo_last` | O(1), last record restores snapshot of Hero HP/gold |
| `ActionStack::undo_last_n(k)` | O(min(k, n)) |
| `ActionStack::clear` | O(n), iterative deletion |
| `TurnQueue::size` | O(1) |
| `TurnQueue::clear` | O(n), iterative deletion |
| `SkillTree::size` | O(1) |
| `SkillTree::clear` | O(n), iterative unlinking and destruction |
| `SkillTree::find` absent or duplicate insert | O(h), h = tree height |

No general `find` or arbitrary traversal method is exposed by the LIFO action stack or FIFO turn queue: doing so would weaken their intended interfaces. Their `peek`/`front` accessors are O(1). The full iterative tree walk uses an explicitly hand-built stack, not `std::stack`.

## Where measurements disagree with simple growth predictions

- **Short O(1) operations are not flat in total elapsed time.** For instance, the `_n` push/peek/pop tests execute ten or one hundred times as many operations at each larger size; their total timing is predicted O(n), even though the cost of *each* operation is O(1). The small 1,000-operation results are also susceptible to clock resolution and optimizer effects, so ratios will not be exact.
- **Allocation makes constant-time inserts vary.** A front insertion is O(1) in algorithmic steps but still allocates a node. Node allocation, allocator caches, and OS memory availability can make list/stack/queue insertion timing jump by more than the naive size ratio. This does not contradict constant-time asymptotic insertion.
- **Traversal constant factors differ.** The recursive SkillTree traversal often runs faster than its iterative counterpart, even though both are O(n). The iterative implementation allocates custom stack frames, while recursion stores its frames on the call stack; their overheads differ, especially on small inputs. On a very deep unbalanced tree the recursion can overflow the call stack, so the iterative option is safer despite that overhead.
- **Shuffled BST operations are not precisely log-scaled.** A randomly shuffled but unbalanced BST is not guaranteed perfectly balanced. Its height depends on the inserted keys and the particular seed. Short successful `find` timings can be dominated by timer resolution, branch prediction, and cache effects. A single search cannot establish a stable asymptotic trend.
- **Sorted insertion degenerates strongly.** Inserting sorted keys sends every node to the right, making a chain instead of a balanced tree. Measured cumulative insertion consequently grows much faster than the shuffled case, reflecting O(n²) total insertion; looking up its deepest element costs O(n) rather than typical O(log n).
- **Linear operations do not scale by exactly ten.** Tail search, tail removal, and full list traversal are O(n), but caches, instruction scheduling, and allocator placement affect exact times. A Big-O expression describes work growth, not a guaranteed wall-clock multiplier.

## Ownership and memory safety

Each next/child pointer uses `std::unique_ptr`; parent and queue-tail links are non-owning. `InventoryList`, `ActionStack`, and `TurnQueue` iteratively detach next pointers in `clear()` and their destructors. `SkillTree` also detaches nodes iteratively so even sorted insertion does not cause recursively nested deletion. Combat undo records store a **non-owning** `Hero*`: callers must keep the target Hero alive as long as it remains in undo history. Tests exercise empty containers, ordering, removal, identical traversal outputs, undo, and large cleanup.

## How to reproduce

In Visual Studio 2022, open the project folder and use Developer PowerShell:

```powershell
cmake --preset course-release
cmake --build --preset course-release --config Release --target build06_benchmark
.\build\course-release\Release\build06_benchmark.exe
```

Use the output printed on that Windows machine to replace the Linux results above if the course requires machine-local measurements. Test with `cmake --build --preset course-debug-msvc --config Debug` and CTest or the `build06_tests.exe` target. No sample output in the Build Sprint instructions has been treated as a measurement.
