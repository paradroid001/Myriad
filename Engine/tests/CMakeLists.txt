add_executable(EngineTests
    MyrIDMap.test.cpp
    MyrIDArray.test.cpp
    Vector2.test.cpp
    Vector2i.test.cpp
    s8.test.cpp
)

target_include_directories(EngineTests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../src"
    "${CMAKE_CURRENT_SOURCE_DIR}/../include"
)

target_link_libraries(EngineTests PRIVATE
    Catch2::Catch2WithMain
    MyriadEngine
)

include(Catch)
catch_discover_tests(EngineTests)
