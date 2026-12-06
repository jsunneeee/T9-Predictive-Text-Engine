# T9-Predictive-Text-Engine

A predictive text engine written in C that recreates the traditional T9 mobile phone input system using a dynamically allocated trie data structure.

## Features

- Numeric keypad-to-word prediction
- Trie-based dictionary storage and retrieval
- Collision resolution using the pound (#) character
- Duplicate word detection
- Dictionary file parsing
- Support for a dictionary containing over 80,000 word entries
- Dynamic memory allocation and recursive deallocation
- Interactive command-line interface
- Automated unit testing

## Implementation

The engine maps lowercase English letters to their corresponding numeric telephone keypad digits. Words are stored in a trie, allowing predictions to be retrieved by traversing the corresponding numeric sequence.

When multiple words share the same numeric representation, additional trie branches support alternative predictions using the pound character.

For an input sequence of length L, prediction requires O(L) trie traversal time.

## Technologies

- C11
- GCC
- GNU Make
- Linux
- Git
- Safe Assert unit testing framework

## Build and Run

Compile the project:

`make`

Run the interactive demonstration:

`./t9_demo small_dictionary.txt`

To use the full dictionary:

`./t9_demo dictionary.txt`

## Example

| Input | Prediction |
|---|---|
| 27753 | apple |
| 2665 | book |
| 2665# | cool |

Example predictions use the small dictionary.

## Testing

Run the automated unit tests:

`./t9_tests`

The current test suite covers:

- Empty dictionary initialization
- Word insertion and retrieval
- Numeric sequence collision resolution

Current test results: 3/3 tests passed.

## Technical Concepts

Trie data structures, algorithmic complexity, dynamic memory management, recursion, pointer manipulation, file I/O, and unit testing.

## Academic Context

Developed as part of CSE 374: Intermediate Programming Concepts and Tools at the University of Washington using course-provided starter materials and testing infrastructure.
