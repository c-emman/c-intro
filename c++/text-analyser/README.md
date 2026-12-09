# Text Analyser (C++)

A command-line program that reads a text file and reports statistics about it. It is a C++ version of the C program in [`text_stats`](../../text_stats/), built as a class so the counting logic can be tested on its own.

## What it reports

- Line count
- Word count
- Character count (every character that is not whitespace)
- Longest word
- Average word length
- The five most common words, most frequent first
- How often every word appears

Words are runs of letters. Punctuation ends a word, so `don't` is counted as `don` and `t`. Letters are lowercased before they are stored, so `The` and `the` are the same word. When two words share a count, the top five lists them in alphabetical order.

The character count is not the same as the C program. That one counts every byte, including spaces and newlines. This one skips whitespace.

## Build

Needs [CMake](https://cmake.org/download/) and a C++17 compiler.

From this folder:

```bash
cmake -S . -B build
cmake --build build
```

That produces two programs in `build/`:

- `analyser`, the interactive program
- `test_analyser`, the tests

`build/` is generated and is listed in `.gitignore`. Delete it and run the two commands again for a clean build.

## Run

```bash
./build/analyser
```

It asks for a file path. Try the samples:

```text
samples/example.txt
samples/empty.txt
```

A path that does not exist prints `Unable to open the file`. The path is read with `std::cin`, so it cannot contain spaces.

## Tests

```bash
ctest --test-dir build --output-on-failure
```

The test opens `samples/example.txt` and `samples/fake_file.txt`, so run it from this folder. CTest is set up to do that. For `samples/example.txt` the expected results are:

| Stat | Value |
|---|---|
| Lines | 3 |
| Words | 15 |
| Characters | 43 |
| Longest word | bird |
| Average word length | 2.6 |
| Top 5 | a 3, the 3, cat 2, and 1, bird 1 |

## Layout

```text
text-analyser/
  CMakeLists.txt
  samples/
    empty.txt
    example.txt
  src/
    TextAnalyser.h      # the class
    TextAnalyser.cpp    # reading and counting
    main.cpp            # asks for a path and prints the results
  tests/
    test_analyser.cpp
```

`TextAnalyser` reads the file in `readFileAndAnalyse` and keeps the results private. Callers read them through the getters. `readFileAndAnalyse` returns `TextAnalyser::OK` or `TextAnalyser::UNABLE_TO_OPEN_FILE`.
