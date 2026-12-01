include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/5376968f6948923e2411081fd9372e71a59d8e77.zip)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(music_catalog_tests music_catalog_test.cpp)

# Подключаем Google Test и нашу библиотеку
target_link_libraries(music_catalog_tests
    PRIVATE
        GTest::gtest_main
        mylib
)

include(GoogleTest)

gtest_discover_tests(music_catalog_tests
    WORKING_DIRECTORY $<TARGET_FILE_DIR:music_catalog_tests>
    DISCOVERY_MODE PRE_TEST
)