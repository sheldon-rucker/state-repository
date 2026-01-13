cmake_minimum_required(VERSION 3.16)
project(agent_demo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Main library
add_library(${PROJECT_NAME}_lib
    src/app.cpp
)

# State repository library
add_library(state_repo_lib
    src/state_store.cpp
    src/protocol.cpp
    src/server.cpp
    src/client.cpp
)

target_include_directories(state_repo_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)

# Main executable
add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_lib)

# State server executable
add_executable(state_server
    src/server_main.cpp
)

target_link_libraries(state_server PRIVATE state_repo_lib)

# State client executable
add_executable(state_client
    src/client_main.cpp
)

target_link_libraries(state_client PRIVATE state_repo_lib)

# Testing
option(BUILD_TESTS "Build the tests" ON)

if(BUILD_TESTS)
    enable_testing()

    # Fetch Google Test
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)

    # Test executable
    add_executable(test_app
        tests/test_app.cpp
    )

    target_link_libraries(test_app
        PRIVATE
        ${PROJECT_NAME}_lib
        GTest::gtest_main
        GTest::gmock
    )

    include(GoogleTest)
    gtest_discover_tests(test_app)

    # State store unit tests
    add_executable(test_state_store
        tests/unit/test_state_store.cpp
    )

    target_link_libraries(test_state_store
        PRIVATE
        state_repo_lib
        GTest::gtest_main
    )

    gtest_discover_tests(test_state_store)

    # Protocol unit tests
    add_executable(test_protocol
        tests/unit/test_protocol.cpp
    )

    target_link_libraries(test_protocol
        PRIVATE
        state_repo_lib
        GTest::gtest_main
    )

    gtest_discover_tests(test_protocol)

    # Integration tests
    add_executable(integration_state_repo
        tests/integration/integration_state_repo.cpp
    )

    target_link_libraries(integration_state_repo
        PRIVATE
        state_repo_lib
        GTest::gtest_main
    )

    gtest_discover_tests(integration_state_repo)
endif()
