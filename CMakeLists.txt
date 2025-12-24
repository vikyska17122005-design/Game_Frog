cmake_minimum_required(VERSION 3.14)
project(FroggerGame)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(sfml GIT_REPOSITORY https://github.com/SFML/SFML.git GIT_TAG 2.6.x)
set(SFML_BUILD_AUDIO FALSE)
set(SFML_BUILD_NETWORK FALSE)
FetchContent_MakeAvailable(sfml)

FetchContent_Declare(sockpp GIT_REPOSITORY https://github.com/fpagliughi/sockpp.git GIT_TAG v0.8.1)
FetchContent_MakeAvailable(sockpp)

FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.14.0)
FetchContent_MakeAvailable(googletest)

add_executable(frogger 
    main.cpp 
    GameLogic.cpp 
    Graphics.cpp
)

target_link_libraries(frogger 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sockpp
)

add_custom_command(TARGET frogger POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:sfml-graphics> 
    $<TARGET_FILE:sfml-window> 
    $<TARGET_FILE:sfml-system>
    $<TARGET_FILE_DIR:frogger>
)

enable_testing()
add_executable(unit_tests 
    tests.cpp 
    GameLogic.cpp 
    Graphics.cpp
)

target_link_libraries(unit_tests 
    gtest 
    gtest_main 
    sfml-graphics 
    sfml-window 
    sfml-system 
    sockpp
)

add_custom_command(TARGET unit_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:sfml-graphics> 
    $<TARGET_FILE:sfml-window> 
    $<TARGET_FILE:sfml-system>
    $<TARGET_FILE:gtest>
    $<TARGET_FILE:gtest_main>
    $<TARGET_FILE_DIR:unit_tests>
)

add_test(NAME AllTests COMMAND unit_tests)