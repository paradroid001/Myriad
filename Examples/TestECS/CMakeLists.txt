project("TestECS" VERSION 0.0.1 DESCRIPTION "An example for the Myriad Game Engine")
cmake_minimum_required(VERSION "3.18.4")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(COMPILE_FLAGS -std=c++17 -Wall -Werror -fno-rtti -fno-exceptions)

add_executable(TestECS)
target_sources(TestECS PRIVATE
    src/mainTestECS.cpp
    src/TestECS.cpp
    src/common.cpp
)

add_executable(TestGameECS)
target_sources(TestGameECS PRIVATE
    src/mainTestGameECS.cpp
    src/TestGameECS.cpp
    src/GameEntity.cpp
    src/common.cpp
)

foreach(EXECUTABLE_NAME IN ITEMS TestECS TestGameECS)
    myriad_apply_mingw_libgcc(${EXECUTABLE_NAME})
    target_compile_options(${EXECUTABLE_NAME} PRIVATE ${COMPILE_FLAGS})
    target_include_directories(${EXECUTABLE_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
    )
    target_link_libraries(${EXECUTABLE_NAME} MyriadEngine)

    if(WIN32)
        add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:${EXECUTABLE_NAME}>
                $<TARGET_FILE_DIR:${EXECUTABLE_NAME}>
            COMMAND_EXPAND_LISTS
        )
    elseif(UNIX AND NOT EMSCRIPTEN)
        add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_FILE:MyriadEngine>
                $<TARGET_FILE_DIR:${EXECUTABLE_NAME}>
            COMMAND_EXPAND_LISTS
        )
    endif()

    if(NOT EMSCRIPTEN)
        add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/shared/res"
                "$<TARGET_FILE_DIR:${EXECUTABLE_NAME}>/shared/res"
        )
    endif()
endforeach()

add_subdirectory(tests)
