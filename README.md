# Placement of Queens

Solving the N queens problem on an N × N board using two methods.

## Input and Output
- Input: K, the board size (from 1 to 100).
- Output: the number of arrangements.

Note: the search time grows very quickly, so large values of K cannot be computed in practice.

## Methods
1. `MethodMatrix`: backtracking on a K × K matrix. All queens start on the main diagonal,
   rows are swapped, and diagonals are checked cell by cell.
2. `MethodBones`: the algorithm from Y.L. Kostyuk's lectures. Occupied columns and diagonals
   are stored in arrays, so each check takes constant time.

## Comparison
| | Matrix | Kostyuk |
|---|---|---|
| Cell check | O(K) | O(1) |
| Pruning | yes | yes |
| Memory | O(K²) | O(K) |
| Pros | simple and visual | faster |
| Cons | slower checks | diagonal indices are harder to understand |

For K = 8, `matrix` is called 2057 times and `Queen` 1965 times.

## Installation and Run

### Requirements
- CLion with a configured C compiler (MinGW, GCC or Clang)

### Steps
1. Clone the repository: `git clone https://github.com/Satadios/Placement-of-queens.git`
2. In CLion, choose **File → Open** and select the `Placement-of-queens` folder.
3. Wait until CMake finishes loading the project.
4. Press **Run** (Shift+F10, on macOS Ctrl+R).