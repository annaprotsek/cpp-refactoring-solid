# RefactoringLab — ЛР №9 (рефакторинг, SOLID)

C++20, CMake, vcpkg (GoogleTest + GoogleMock).

| Каталог | Зміст |
|---|---|
| `part1_library/` | Рефакторинг системи управління бібліотекою: `original/main.cpp` (до), `include/`+`src/` (після), `demo/`, `tests/` |
| `part2_leaderboard/` | Kata LeaderBoard (Racing Car Katas): `original/` (до), `include/`+`source/` (після), `demo/`, `tests/` |

## Цілі збирання
- `LibraryOriginal`, `LibraryDemo`, `LibraryTests`
- `LeaderBoardDemo`, `LeaderBoardTests`
- `CharacterizationOriginal` / `CharacterizationRefactored` — один і той самий файл тестів проти старого й нового коду

## Збирання (Windows, Developer PowerShell for VS, x64)
```powershell
& "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\Launch-VsDevShell.ps1" -Arch amd64 -HostArch amd64
cmake --preset default
cmake --build build
ctest --test-dir build --output-on-failure
.\build\part1_library\LibraryOriginal.exe
.\build\part1_library\LibraryDemo.exe
.\build\part2_leaderboard\LeaderBoardDemo.exe
```
Шлях до vcpkg задано в `CMakePresets.json` (`C:/vcpkg`).

Оригінальний код LeaderBoard: Emily Bache, Racing-Car-Katas, MIT (див. `part2_leaderboard/original/LICENSE-Racing-Car-Katas.txt`).
