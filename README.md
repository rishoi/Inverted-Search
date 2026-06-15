# Inverted Search

A command-line application developed in C that creates and manages an inverted index for efficient word-based searching across multiple text files. The project organizes words and their occurrences using hash tables and linked lists, enabling quick retrieval of information from a collection of documents.

## Features

* Creates an inverted index from multiple text files.
* Searches for words and displays their occurrence details.
* Displays the complete database in a structured format.
* Supports updating an existing database from a backup file.
* Saves the generated database for future use.
* Validates input files before processing.
* Prevents duplicate file entries during database creation.
* Uses hash tables and linked lists for efficient storage and retrieval.
* Handles file-related and user-input errors gracefully.

## Working

The application accepts multiple text files as input and processes each word present in those files. Words are stored in a hash table, where each entry maintains information about the files in which the word appears and the corresponding occurrence count.

The generated database can be displayed, searched, saved to a backup file, or restored later using the update functionality.

## Project Structure

├── main.c            - Program execution and menu handling

├── validation.c      - Input file validation

├── file_list.c       - File list management

├── create_db.c       - Database creation

├── display_db.c      - Database display operations

├── search_db.c       - Word search functionality

├── save_db.c         - Database backup functionality

├── update_db.c       - Database restoration and update

├── header.h          - Structure definitions and declarations

├── file1.txt         - Sample input file

├── file2.txt         - Sample input file

├── file3.txt         - Sample input file

├── backup.txt        - Database backup file

└── Makefile          - Build automation

## Data Structures Used

* Hash Tables
* Singly Linked Lists
* Dynamic Memory Allocation

## Applications

* Document indexing
* Keyword-based search systems
* Information retrieval systems
* Search engine fundamentals
