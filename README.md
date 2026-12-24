# Spell Checker System

A console-based spell checker written in C++ using a **Trie (prefix
tree)** data structure. The dictionary of 742 words is loaded from
`dictionary.txt` into the Trie at startup.

![Spell Checker sample output](sample-output.png)

## Features

Menu-driven system with 9 options:

1. **Insert Word** - add a new word to the dictionary Trie
2. **Search Word** - check if a word is spelled correctly, with
   "Did You Mean" suggestions if it is not
3. **Word Suggestions** - enter a prefix and see all matching words
4. **Count Total Words** - count words stored in the Trie
5. **Display Dictionary** - list all dictionary words in order
6. **Check Sentence** - check every word of a sentence and mark each
   as Correct or Incorrect, with suggestions for incorrect words
7. **Delete Word** - remove a word from the dictionary
8. **Search History** - view previously searched words
9. **Exit**

## Concepts used

- Trie data structure (26-child nodes, end-of-word flag)
- Recursion (display, counting, deletion)
- File handling (loading `dictionary.txt`)
- Case-insensitive matching
- Object-oriented programming

## Files

| File | Description |
|---|---|
| `spell_checker.cpp` | Complete source code |
| `dictionary.txt` | 742-word dictionary loaded at startup |

## How to run

Keep `spell_checker.cpp` and `dictionary.txt` in the same folder, then
compile and run on Windows (the code uses `conio.h` and `system("cls")`):

```bash
g++ spell_checker.cpp -o spell_checker
./spell_checker
```

Or open it in Dev-C++ / Code::Blocks and press Run.

## Author

Zainab Wasim

## License

MIT License - see [LICENSE](LICENSE).
