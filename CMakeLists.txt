cmake_minimum_required(VERSION 3.10)
project(ModernCpp VERSION 1.0.0 LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MODERN_CPP_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)

if(MSVC)
    add_compile_options(/W4 /permissive- /utf-8 /Zc:__cplusplus)
    if(MODERN_CPP_WARNINGS_AS_ERRORS)
        add_compile_options(/WX)
    endif()
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
    if(MODERN_CPP_WARNINGS_AS_ERRORS)
        add_compile_options(-Werror)
    endif()
endif()

set(CPP11_SOURCES
    src/cpp11/01_type_deduction.cpp
    src/cpp11/02_range_for.cpp
    src/cpp11/03_lambda.cpp
    src/cpp11/04_smart_pointers.cpp
    src/cpp11/05_rvalue_move.cpp
    src/cpp11/06_perfect_forward.cpp
    src/cpp11/07_constexpr.cpp
    src/cpp11/08_constructors.cpp
    src/cpp11/09_enum_class.cpp
    src/cpp11/10_nullptr_static_assert.cpp
)

set(CPP14_SOURCES
    src/cpp14/01_generic_lambda.cpp
    src/cpp14/02_lambda_capture.cpp
    src/cpp14/03_return_type_deduction.cpp
    src/cpp14/04_variable_templates.cpp
    src/cpp14/05_aggregate_init.cpp
    src/cpp14/06_make_unique.cpp
    src/cpp14/07_binary_literals.cpp
)

set(CPP17_SOURCES
    src/cpp17/01_structured_bindings.cpp
    src/cpp17/02_if_constexpr.cpp
    src/cpp17/03_fold_expressions.cpp
    src/cpp17/04_ctad.cpp
    src/cpp17/05_inline_variables.cpp
    src/cpp17/06_optional_variant_any.cpp
    src/cpp17/07_filesystem.cpp
    src/cpp17/08_parallel_algorithms.cpp
)

foreach(source ${CPP11_SOURCES})
    get_filename_component(name ${source} NAME_WE)
    add_executable(cpp11_${name} ${source})
    set_target_properties(cpp11_${name} PROPERTIES
        CXX_STANDARD 11
        CXX_STANDARD_REQUIRED ON
    )
endforeach()

foreach(source ${CPP14_SOURCES})
    get_filename_component(name ${source} NAME_WE)
    add_executable(cpp14_${name} ${source})
    set_target_properties(cpp14_${name} PROPERTIES
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED ON
    )
endforeach()

foreach(source ${CPP17_SOURCES})
    get_filename_component(name ${source} NAME_WE)
    add_executable(cpp17_${name} ${source})
    set_target_properties(cpp17_${name} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED ON
    )
    if(UNIX)
        target_link_libraries(cpp17_${name} pthread)
    endif()
endforeach()

if(BUILD_TESTING)
    foreach(source ${CPP11_SOURCES})
        get_filename_component(name ${source} NAME_WE)
        add_test(NAME smoke_cpp11_${name} COMMAND cpp11_${name})
    endforeach()

    foreach(source ${CPP14_SOURCES})
        get_filename_component(name ${source} NAME_WE)
        add_test(NAME smoke_cpp14_${name} COMMAND cpp14_${name})
    endforeach()

    foreach(source ${CPP17_SOURCES})
        get_filename_component(name ${source} NAME_WE)
        add_test(NAME smoke_cpp17_${name} COMMAND cpp17_${name})
    endforeach()

    set_tests_properties(smoke_cpp11_04_smart_pointers PROPERTIES
        PASS_REGULAR_EXPRESSION
            "unique_ptr custom deleter released FILE;Polymorphic draw: circle;Aliasing pointer shares owner: true;Cache entry expired and was recreated;Parent and Child destroyed without cycle;shared_from_this owner count: 2;Never create two shared_ptr objects from one raw pointer")
    set_tests_properties(smoke_cpp14_03_return_type_deduction PROPERTIES
        PASS_REGULAR_EXPRESSION "factorial\\(5\\) = 120")
    set_tests_properties(smoke_cpp17_06_optional_variant_any PROPERTIES
        PASS_REGULAR_EXPRESSION "optional and variant are type-safe")
endif()

add_library(file_stats_core
    src/file_stats/file_stats.cpp
)
target_include_directories(file_stats_core PUBLIC src)
target_compile_features(file_stats_core PUBLIC cxx_std_17)

add_executable(file_stats src/file_stats/main.cpp)
target_link_libraries(file_stats PRIVATE file_stats_core)

if(BUILD_TESTING)
    add_executable(file_stats_tests tests/file_stats_tests.cpp)
    target_link_libraries(file_stats_tests PRIVATE file_stats_core)
    add_test(NAME file_stats_tests COMMAND file_stats_tests)

    add_test(NAME file_stats_usage
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:file_stats>"
            "-DEXPECTED_CODE=1"
            "-DEXPECTED_TEXT=Usage:"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_cli.cmake")

    add_test(NAME file_stats_missing_path
        COMMAND ${CMAKE_COMMAND}
            "-DPROGRAM=$<TARGET_FILE:file_stats>"
            "-DARGUMENT=${CMAKE_CURRENT_BINARY_DIR}/path-that-does-not-exist"
            "-DEXPECTED_CODE=2"
            "-DEXPECTED_TEXT=Path does not exist"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_cli.cmake")
endif()

message(STATUS "C++11 examples: ${CPP11_SOURCES}")
message(STATUS "C++14 examples: ${CPP14_SOURCES}")
message(STATUS "C++17 examples: ${CPP17_SOURCES}")
