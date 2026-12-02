# Refactoring Legacy Code with SOLID (C++20)

Two refactoring exercises, each kept as **before** and **after**, with tests proving the behaviour did not change.

> Study project (university course).

| Folder | Content |
|---|---|
| `part1_library/` | library management system: `original/main.cpp` (before) → `include/` + `src/` (after), with `demo/` and `tests/` |
| `part2_leaderboard/` | LeaderBoard kata (Racing Car Katas): `original/` (before) → `include/` + `source/` (after), with `demo/` and `tests/` |

## Techniques

- Dependency inversion via interfaces (`IBookRepository`, `IBookPrinter`, `INotifier`, `IRace`, `IScoringSystem`)
- Strategy for scoring systems and tie-breakers
- **Characterization tests**: the same test file runs against the original and the refactored code
- GoogleTest + GoogleMock

## Build targets

`LibraryOriginal`, `LibraryDemo`, `LibraryTests`, `LeaderBoardDemo`, `LeaderBoardTests`, `CharacterizationOriginal`, `CharacterizationRefactored`

## Build (Windows, x64 Developer PowerShell)

```powershell
cmake --preset default
cmake --build build
ctest --test-dir build --output-on-failure
```

vcpkg path is set in `CMakePresets.json` (`C:/vcpkg`).

Original LeaderBoard code: Emily Bache, Racing-Car-Katas, MIT (see `part2_leaderboard/original/LICENSE-Racing-Car-Katas.txt`).
