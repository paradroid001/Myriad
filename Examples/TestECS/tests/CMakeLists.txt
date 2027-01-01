add_executable(TestECSTests
    ECS.test.cpp
)

target_include_directories(TestECSTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/../src"
)

target_link_libraries(TestECSTests PRIVATE
    Catch2::Catch2WithMain
)

include("${CMAKE_SOURCE_DIR}/shared/vendor/catch2/extras/Catch.cmake")
catch_discover_tests(TestECSTests)
