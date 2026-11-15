# Частина 2: Kata «LeaderBoard» (Racing Car Katas)

# --- Початковий код (еталон «до рефакторингу») ---
add_library(LeaderBoardOriginal STATIC
    original/source/Driver.cpp original/source/Race.cpp
    original/source/SelfDrivingCar.cpp original/source/LeaderBoard.cpp)
target_include_directories(LeaderBoardOriginal PUBLIC original/include)

# --- Рефакторингова версія ---
add_library(LeaderBoard STATIC
    source/Driver.cpp source/Race.cpp source/SelfDrivingCar.cpp source/LeaderBoard.cpp)
target_include_directories(LeaderBoard PUBLIC include)

# --- Характеризаційні тести: один файл, дві цілі ---
add_executable(CharacterizationOriginal tests/CharacterizationTests.cpp)
target_link_libraries(CharacterizationOriginal PRIVATE LeaderBoardOriginal GTest::gtest GTest::gtest_main)
add_test(NAME CharacterizationOriginal COMMAND CharacterizationOriginal)

add_executable(CharacterizationRefactored tests/CharacterizationTests.cpp)
target_link_libraries(CharacterizationRefactored PRIVATE LeaderBoard GTest::gtest GTest::gtest_main)
add_test(NAME CharacterizationRefactored COMMAND CharacterizationRefactored)

# --- Тести рефакторингу та розширення ---
add_executable(LeaderBoardTests tests/RefactoredTests.cpp)
target_link_libraries(LeaderBoardTests PRIVATE LeaderBoard GTest::gtest GTest::gmock GTest::gtest_main)
add_test(NAME LeaderBoardTests COMMAND LeaderBoardTests)

add_executable(LeaderBoardDemo demo/main.cpp)
target_link_libraries(LeaderBoardDemo PRIVATE LeaderBoard)
