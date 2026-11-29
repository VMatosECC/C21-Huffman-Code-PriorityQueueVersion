# Huffman Coding in C++

A compact C++ program that builds a **Huffman tree** for a piece of text and
prints the resulting **variable-length binary code** for each character.
It is written as a teaching example: every step of the algorithm is printed,
so you can follow how the tree is built.

---

## What is Huffman coding?

Huffman coding is a lossless compression method. Instead of spending the same
number of bits on every character (8 bits in ASCII), it gives **short codes to
frequent characters** and **longer codes to rare ones**. The result is the
shortest possible prefix code for the given character frequencies: no code is
the beginning of another, so the encoded bits can be decoded without
separators.

For the text `"Mississippi"` (11 characters):

| Encoding | Bits |
|---|---|
| ASCII (8 bits per character) | 88 |
| Fixed-length code (2 bits for 4 symbols) | 22 |
| **Huffman code** | **21** |

---

## How the program works

1. **Count frequencies.** `countFrequencies(text)` counts each character and
   returns `{frequency, symbol}` pairs. Counting ignores case by default, so
   `'m'` and `'M'` are the same symbol.
2. **Build a min-heap.** Each symbol becomes a leaf `Node`, and all leaves go
   into a `std::priority_queue` ordered by frequency, lowest first.
3. **Merge.** While more than one node remains:
   - remove the two nodes with the lowest frequencies,
   - create a parent whose frequency is their sum,
   - make the first node the left child and the second the right child,
   - push the parent back into the heap.
4. **Label.** The last node in the heap is the root. A pre-order traversal
   (`preorderLabeling`) assigns `0` to every left branch and `1` to every right
   branch. A leaf's code is the path from the root down to it.
5. **Clean up.** `destroyTree` frees every node in post-order.

### Example: `"Mississippi"`

Frequencies: `I = 4`, `M = 1`, `P = 2`, `S = 4`

```
            SMPI (11)
           0/      \1
        S (4)      MPI (7)
                  0/     \1
              MP (3)      I (4)
             0/   \1
          M (1)   P (2)
```

| Symbol | Frequency | Code | Bits used |
|---|---|---|---|
| S | 4 | `0` | 4 × 1 = 4 |
| I | 4 | `11` | 4 × 2 = 8 |
| M | 1 | `100` | 1 × 3 = 3 |
| P | 2 | `101` | 2 × 3 = 6 |
| | | **Total** | **21** |

---

## Building and running

The program is a single file, `huffman.cpp`, and uses only the standard
library. C++14 or later is required.

### Visual Studio 2022
1. Create an empty C++ **Console App** project.
2. Add `huffman.cpp` to the project.
3. Press **Ctrl+F5**.

### g++ / clang++
```bash
g++ -std=c++14 -Wall huffman.cpp -o huffman
./huffman
```

To encode a different text, change this line in `main`:

```cpp
string text = "Mississippi";
```

---

## Sample output

```
 Node[   left:    null,  right:   null,  parent:  null,  isLeft: T,  freq:    4,  symbol:S]
 Node[   left:    null,  right:   null,  parent:  null,  isLeft: T,  freq:    2,  symbol:P]
 Node[   left:    null,  right:   null,  parent:  null,  isLeft: T,  freq:    1,  symbol:M]
 Node[   left:    null,  right:   null,  parent:  null,  isLeft: T,  freq:    4,  symbol:I]

Parent Node   Node[   left:       M,  right:      P,  parent:  null,  isLeft: T,  freq:    3,  symbol:MP]
 Left Child   Node[   left:    null,  right:   null,  parent:    MP,  isLeft: T,  freq:    1,  symbol:M]
 Right Child  Node[   left:    null,  right:   null,  parent:    MP,  isLeft: F,  freq:    2,  symbol:P]
...
 Huffman Code
 S	0
 M	100
 P	101
 I	11
 +++ Deleting S
 ...
 +++ Deleting SMPI
```

The `+++ Deleting` lines come from the `Node` destructor. Each node is deleted
exactly once, which confirms that no memory leaks.

---

## Code overview

| Component | Purpose |
|---|---|
| `struct Node` | A tree node: frequency, symbol, bit code, `isleft` flag, and `leftChild` / `rightChild` / `parent` pointers. Copying is disabled with `= delete`. |
| `struct CompareFrequency` | Comparator that turns `std::priority_queue` (a max-heap by default) into a **min-heap** by frequency. |
| `countFrequencies()` | Builds the `{frequency, symbol}` list from a string, using a `std::map`. |
| `preorderLabeling()` | Assigns the `0`/`1` codes and prints the code of each single-character symbol. |
| `destroyTree()` | Frees all nodes (post-order). |

### Design notes

- **Pointers in the heap need a comparator.** A container of `Node*` would
  otherwise compare memory addresses, not frequencies. That bug produces a
  valid-looking tree with the wrong codes.
- **`>` gives a min-heap.** `std::priority_queue` puts the *largest* element
  on top, so the comparator uses `>` to keep the *lowest* frequency on top.
- **Ties.** When two symbols have the same frequency (here `S` and `I`), the
  tie can be broken either way. Different choices give different codes but the
  **same optimal total**, because Huffman codes are not unique.

---

## Limitations

This is a teaching program, not a compression tool.

- It prints the code table but does not encode or decode actual text.
- **Empty input is not handled:** calling `pq.top()` on an empty heap is
  undefined behavior. Check that `text` is not empty before building the tree.
- **A text with only one distinct character** (for example `"aaa"`) gets an
  empty code, because the root is also the only leaf. A common fix is to assign
  that symbol the code `0`.
- Spaces and punctuation are counted as symbols. A space is printed as a blank,
  so its line looks empty in the code table.

---

## Possible extensions

- Encode the input text into a bit string and decode it back.
- Report the compression ratio against 8-bit ASCII.
- Print a space as `␣` or `"space"` in the code table.
- Read the text from a file or from the keyboard.
