# Snakes n Ladders

Classic snakes and ladders implemented three ways to showcase different programming paradigms. Each version supports a 100-square board with fixed snakes, ladders, optional mines that force players to skip a turn, human-versus-human play, and a lightweight AI opponent.

## Implementations at a Glance
- C++ (oop-cpp/main.cpp) demonstrates an object-oriented design with abstract player types and a reusable Game class.
- C (procedural-c/main.c) recreates the same rules using global state and plain structs to show procedural flow.
- Prolog (logic-prolog/snakes_n_ladders.pl) expresses the rules as predicates and relies on recursion for the turn loop.

## Building the native versions (C++ and C)
Requirements: a C++14 capable compiler, C compiler, and CMake 3.16 or newer.

```
cmake -S . -B build
cmake --build build
./build/snakes_n_ladders             # C++ executable
./build/snakes_n_ladders_in_c        # C executable
```

Both binaries launch a text UI that draws the board, prompts for player names, and lets you choose between a second human or the built-in AI.

## Running the Prolog version
Requirements: SWI-Prolog 8.x or newer.

```
swipl -s logic-prolog/snakes_n_ladders.pl -g start_game
```

When prompted for menu choices inside SWI-Prolog, terminate numeric inputs with a trailing period (for example, `1.`) to satisfy Prolog's parser.

## Project structure
- oop-cpp/: C++ object-oriented implementation.
- procedural-c/: C procedural implementation.
- logic-prolog/: Prolog implementation.
- CMakeLists.txt: shared build configuration for the native targets.

## Customising the board
Each implementation keeps its snakes, ladders, and mine locations near the top of its main source file. Adjust the associated arrays or predicates to experiment with your own layouts.

## License
Distributed under the MIT License. See LICENSE for details.