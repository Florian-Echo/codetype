# CodeType

A single-file C++17 typing trainer designed for Cxxdroid on Android tablets. Also supports Linux terminals and Windows consoles.

## Features

- 12 C++ code exercises: operators, I/O, loops, STL, algorithms, complete programs
- Random English word exercises: 3,347 unique words (1,453 common, 1,909 advanced, with some overlap); 10, 25, or 50 words per round
- Avoids repeating the last 500 generated words, even after restarting when local storage is writable
- Real-time per-character feedback on interactive terminals; line-mode fallback
- CPM, accuracy, elapsed time, and frequent mistakes
- Optional automatic indentation, custom ASCII C++ files, and local practice history

## Android / Cxxdroid

Download the source in a terminal:

```sh
curl -fL https://raw.githubusercontent.com/Florian-Echo/codetype/main/codetype.cpp -o Download/codetype.cpp
```

Open the file in Cxxdroid, select C++17 if needed, and run it. No third-party libraries are required.

The default input mode automatically detects whether the console supports real-time typing. Select menu 5 to use line mode if individual keypresses or colors do not work. In real-time mode, press Esc or Ctrl+C to cancel an exercise. In line mode, enter `:quit`.

History is stored in `codetype_history.txt` and recent generated words in `codetype_recent_words.txt` in the working directory (if writable). Custom practice accepts ASCII C++ files up to 30,000 bytes; tabs are normalized to four spaces.

## Compile from a terminal

```sh
g++ -std=c++17 -O2 codetype.cpp -o codetype
./codetype
```

CPM is correct characters per minute. Standard WPM for English words is CPM divided by five.
