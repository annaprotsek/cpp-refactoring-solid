# Частина 1: рефакторинг системи управління бібліотекою

add_executable(LibraryOriginal original/main.cpp)

add_library(LibraryCore src/Library.cpp)
target_include_directories(LibraryCore PUBLIC include)

add_executable(LibraryDemo demo/main.cpp)
target_link_libraries(LibraryDemo PRIVATE LibraryCore)

add_executable(LibraryTests tests/LibraryTests.cpp)
target_link_libraries(LibraryTests PRIVATE LibraryCore GTest::gtest GTest::gmock GTest::gtest_main)
add_test(NAME LibraryTests COMMAND LibraryTests)
