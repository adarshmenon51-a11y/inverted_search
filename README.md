# Inverted Search Engine in C

## Overview

A file-based Inverted Search Engine developed using C programming language. The project uses hashing and linked lists to efficiently index words from multiple text files and retrieve the files containing a specific search term.

Unlike traditional searching methods, an inverted search maintains a mapping between each unique word and the files in which it appears, along with its frequency of occurrence.

## Features

- **Database Creation:** Reads multiple `.txt` files and creates an inverted index.
- **Word Indexing:** Extracts unique words and maintains their file occurrence count.
- **Hashing:** Uses a hash table to organize indexed words for efficient retrieval.
- **File Tracking:** Maintains the filename and word frequency for each indexed word.
- **Search Operation:** Searches for a specific word and displays the files containing it along with their occurrence counts.
- **Database Display:** Displays the complete inverted index in a structured format.
- **Database Update:** Updates the existing database using additional text files.
- **Database Save:** Saves the generated database into a backup file.
- **Database Restore:** Reconstructs the database from a previously saved backup file.

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| Hash Table | Organizes indexed words into buckets. |
| Linked List | Stores words associated with hash table entries. |
| Singly Linked List | Maintains filenames and their occurrence counts. |

## Operations

1. **Create Database:** Processes the input text files and builds the inverted index.
2. **Display Database:** Displays all indexed words, their file counts, filenames, and word frequencies.
3. **Search Database:** Searches for a given word and retrieves its associated file information.
4. **Update Database:** Adds new records from a backup file to the existing database.
5. **Save Database:** Stores the current database in a backup file for future use.

## Project Structure

```text
Inverted_Search/
│
├── main.c
├── create.c
├── display.c
├── search.c
├── update.c
├── save.c
├── inverted.h
├── f1.txt
├── f2.txt
|__ main.c
└── first_db.txt
```

## Compilation

Compile all C source files using GCC:

```bash
gcc *.c -o inverted_search
```

## Execution

Run the executable:

```bash
./a.out f1.txt f2.txt f3.txt
```

## Concepts Implemented

- C Programming
- Hashing and Hash Tables
- Singly Linked Lists
- Dynamic Memory Allocation
- File Handling
- String Manipulation
- Pointers and Structures
- Database Management Concepts
- Searching and Indexing Algorithms

## Learning Outcomes

- Gained practical experience implementing hash tables and linked lists in C.
- Understood how inverted indexing works in search engines.
- Improved understanding of dynamic memory allocation and pointer manipulation.
- Developed file-handling techniques for persistent data storage.
- Learned to organize and retrieve data efficiently using appropriate data structures.

## Author

**Adarsh Menon**

Electronics and Communication Engineering Student

[GitHub](https://github.com/)
