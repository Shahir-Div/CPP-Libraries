# C++ Libraries (header-only)

Small utility libraries I built while following the ProgrammingAdvices roadmap. They simulate
the kind of helpers that the standard library does not give you out of the box: strings, dates,
random data / text utilities, and safe console input. The same libraries are reused in my
Bank System project.

| Library | What it does |
|---------|--------------|
| `clsString` | Word count, upper/lower first letters, invert case, count letters / vowels, split / join, trim, reverse words, replace word, remove punctuation |
| `clsDate` | Leap years, days/hours/minutes/seconds in a year or month, day of week, month & year calendars, add / subtract days, weeks, months, years, decades..., date comparison, difference in days, business days, vacation return date |
| `clsUtil` | Random numbers / characters / words / keys, array fill and shuffle, swap, encrypt / decrypt text, number to words |
| `clsInputValidate` | Read numbers safely (re-asks on wrong input), numbers or dates between a range, read a word |

Every function exists as a **static** version (takes the value) and, where it makes sense, as an
**object** version (works on the object itself).

## Project structure
```
Libraries/         clsString.h, clsDate.h, clsUtil.h, clsInputValidate.h
LibrariesDemo/     small console tour of the libraries (Visual Studio project)
Tests/Tests.cpp    self-checks (no framework needed)
CPP-Libraries.sln  Visual Studio 2022 solution
```
`clsDate.h` includes `clsString.h`, `clsUtil.h` and `clsInputValidate.h` include `clsDate.h`,
so including any library brings what it needs.

## Usage
```cpp
#include "Libraries/clsDate.h"
#include "Libraries/clsUtil.h"

clsDate Date(29, 2, 2024);
Date.IncreaseDateByOneYear();               // 28/2/2025
cout << clsUtil::NumberToText(1234);        // One Thousand Two Hundred Thirty Four
```

## Build
- **Visual Studio 2022**: open `CPP-Libraries.sln` and run (`LibrariesDemo`).
- **Tests**: add `Tests/Tests.cpp` to a console project, or with clang/gcc on Linux:
  `clang++ -std=c++17 -fms-extensions -fdeclspec Tests/Tests.cpp -o tests && ./tests`

The libraries use `__declspec(property)` (a Microsoft extension), so they target MSVC.

## Notes (known limits, kept on purpose)
- `clsString::Split` skips empty parts (`"a,,b"` gives `a`, `b`).
- `clsInputValidate::ReadString` reads one word (`cin >> S`).
- Weekend in `clsDate` is Friday and Saturday.
- Enum name `SamallLetter` in `clsUtil` is kept as in the course/bank project code so both stay compatible.

## Author
Mohammed Shahir Hawara - [LinkedIn](https://www.linkedin.com/in/mohammed-shahir-hawara-5627aa3b9)
