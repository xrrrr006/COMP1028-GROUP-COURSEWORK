# COMP1028 Group Coursework

This project is a command-line document search and information retrieval
system written in standard C11 for the COMP1028 Programming and Algorithms
coursework.

## Modules

- Module A - File Loading and Tokenization: reads document paths from a file,
  loads each document, normalizes words, and records document metadata.
- Module B - Inverted Index: stores terms and their per-document frequencies
  in a hash table with linked posting lists.
- Module C - Search and Ranking: looks up query terms, adds their term
  frequencies, and ranks results with Bubble Sort. Equal scores are ordered by
  ascending Document ID.
- Module D - Interface, Report and Benchmark: provides the menu, collection and
  per-document statistics, report output, and a comparison between linear
  search and inverted-index lookup.

## Compile

From the project directory, run:

```sh
clang -std=c11 -Wall -Wextra -Werror interface.c file_tokenizer.c inverted_index.c search.c search_integration.c ranking.c report.c benchmark.c -o search_system
```

No third-party libraries are required.

## Run

```sh
./search_system
```

Menu option 1 loads the collection and builds the index. Option 2 clears and
rebuilds the index from the same file list. Load a collection before using the
statistics, search, report, benchmark, or per-document statistics options.

## Using filelist.txt

`filelist.txt` contains one document path per line. Relative paths are resolved
from the directory where the program is run. Absolute paths and paths containing
spaces are supported; do not add quotation marks around a path. Missing files
are skipped with a warning. A path must fit within the `ir_max_path` limit in
`ir_common.h`.

Example:

```text
./test_data/doc01.txt
./test_data/doc02.txt
./test_data/doc03.txt
```

## Scoring

For each distinct query term, the system obtains its frequency in each matching
document. The basic relevance score is:

```text
score(document) = frequency(term 1) + frequency(term 2) + ...
```

Repeated query terms are counted once. Results are sorted by descending score;
equal scores use ascending Document ID.

## Known limitations

- The index is stored in memory and is rebuilt each time the program starts.
- Tokens contain alphabetic characters only, are converted to lowercase, and
  ordinary punctuation separates words.
- There is no stemming, stop-word removal, phrase search, wildcard search,
  TF-IDF, persistent index, or graphical interface.
- A query supports at most `ir_max_queries` distinct terms and the collection
  supports at most `ir_max_document` successfully loaded documents.
- The benchmark accepts one normalized keyword and timing varies by computer,
  dataset, and current system load.
