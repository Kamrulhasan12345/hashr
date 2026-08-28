# hashr

A hash table program for the CSE208 sessional assignment.

The program builds a hash table. The table stores key-value pairs. The program
then measures the table with three collision methods and two hash functions.

## Requirements

You need these tools:

- A C++ compiler with C++17 support
- CMake, version 3.15 or higher
- Ninja or Make

## How to build the program

1. Configure the build:

```bash
cmake -S . -B build -G Ninja
```

2. Build the program:

```bash
cmake --build build
```

The compiler writes the program to `build/hashr`.

## How to run the program

Run the program from the project directory:

```bash
./build/hashr
```

The program prints a report to the screen. To keep the report in a file, use
this command:

```bash
./build/hashr > report.txt
```

## What the program does

The program does these steps:

1. It makes 10000 unique words. Each word has 10 lowercase letters.
2. It puts each word in the table as a key. The value is the generation number
   of the word.
3. It counts the collisions for each collision method and each hash function.
4. It searches for 1000 words from the same set of words.
5. It counts the average number of table accesses for one search.
6. It prints the results in a table.

## Settings

All settings are in `include/config.h`. Change the values in this file to change
the behavior of the program. Do not change the values in other files.

| Setting             | Default | Function                              |
|---------------------|---------|---------------------------------------|
| `INITIAL_SIZE`      | 13      | The first size of the table           |
| `UPPER_LOAD_FACTOR` | 0.5     | The limit for an expansion            |
| `LOWER_LOAD_FACTOR` | 0.25    | The limit for a compaction            |
| `C1`, `C2`          | 3, 5    | The constants for the custom probe    |
| `NUM_WORDS`         | 10000   | The number of words to make           |
| `WORD_LENGTH`       | 10      | The number of letters in one word     |
| `NUM_SEARCHES`      | 1000    | The number of words to search for     |

## Hash functions

The program uses two hash functions:

- **Hash1** is djb2. See `src/hash/djb2.cpp`.
- **Hash2** is FNV-1a. See `src/hash/fnv1a.cpp`.

The program also uses an auxiliary hash function. The open addressing methods
use this function for the probe step. See `aux_hash` in `src/hash/fnv1a.cpp`.

## Collision methods

The table can use one of three methods:

- **Chaining** keeps a list of the elements in each slot.
- **Double hashing** moves `aux_hash(key)` slots for each probe.
- **Custom probing** moves `C1 * i * aux_hash(key) + C2 * i * i` slots.

## Table size

The size of the table is always a prime number.

- If the load factor is more than `UPPER_LOAD_FACTOR`, the table becomes larger.
  The new size is the smallest prime number that is more than two times the old
  size.
- If the load factor is less than `LOWER_LOAD_FACTOR`, the table becomes
  smaller. The new size is the largest prime number that is less than one half
  of the old size.
- The table does not become smaller than `INITIAL_SIZE`.

An expansion occurs only after n/2 insertions. A compaction occurs only after
n/2 deletions. Here, n is the number of elements at the time of the last change
of size.

## Files

| Path                                | Contents                             |
|-------------------------------------|--------------------------------------|
| `include/config.h`                  | All settings                         |
| `include/hash_table.h`              | The hash table class                 |
| `include/collision.h`               | The names of the collision methods   |
| `include/generators.h`              | The word generator classes           |
| `include/hashes.h`                  | The hash function declarations       |
| `src/hashr.cpp`                     | The main program and the report      |
| `src/hash/djb2.cpp`                 | Hash1                                |
| `src/hash/fnv1a.cpp`                | Hash2 and the auxiliary hash         |
| `src/word/unique.cpp`               | The generator of unique words        |
| `src/word/plain/random-1/`          | The generator of random letter words |
| `src/word/plain/pass/`              | The generator of example words       |

CMake finds all `.cpp` files in `src/` automatically. To add a source file, put
the file in `src/` and build the program again. Do not change `CMakeLists.txt`.

## How to add a word generator

1. Make a new class in `include/generators.h`. The class must inherit from
   `WordGenerator`.
2. Make a new `.cpp` file in `src/word/`.
3. Write the `generate_word` function in the new file.
4. Build the program again.

The `generate_unique_words` function is available to all generators. This
function removes the duplicate words.
