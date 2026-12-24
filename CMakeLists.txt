cmake_minimum_required(VERSION 3.24)
project(faultq VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(FAULTQ_BUILD_PYTHON "Build nanobind Python extension module" ON)
option(FAULTQ_BUILD_TESTS "Build C++ GoogleTest suite" ON)
option(FAULTQ_BUILD_BENCHMARKS "Build C++ Google Benchmark suite" OFF)
option(FAULTQ_ENABLE_OPENMP "Enable OpenMP parallelization for StateVector kernels" ON)
option(FAULTQ_ENABLE_NATIVE_SIMD "Enable -march=native / /arch:AVX2 in release builds" OFF)

# ---------------------------------------------------------------------------
# Core C++20 static/object library: libfaultq
# ---------------------------------------------------------------------------
add_library(faultq_core STATIC
    cpp/src/ir.cpp
)
add_library(faultq::core ALIAS faultq_core)

target_include_directories(faultq_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/cpp/include>
)
target_compile_features(faultq_core PUBLIC cxx_std_20)
set_target_properties(faultq_core PROPERTIES POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    target_compile_options(faultq_core PRIVATE /W4 /permissive-)
    if(FAULTQ_ENABLE_NATIVE_SIMD)
        target_compile_options(faultq_core PRIVATE /arch:AVX2)
    endif()
else()
    target_compile_options(faultq_core PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
    if(FAULTQ_ENABLE_NATIVE_SIMD)
        target_compile_options(faultq_core PRIVATE -march=native)
    endif()
endif()

if(FAULTQ_ENABLE_OPENMP)
    find_package(OpenMP QUIET)
    if(OpenMP_CXX_FOUND)
        target_link_libraries(faultq_core PUBLIC OpenMP::OpenMP_CXX)
        target_compile_definitions(faultq_core PUBLIC FAULTQ_HAS_OPENMP=1)
    endif()
endif()

# ---------------------------------------------------------------------------
# Python bindings via nanobind
# ---------------------------------------------------------------------------
if(FAULTQ_BUILD_PYTHON)
    find_package(Python 3.11 REQUIRED COMPONENTS Interpreter Development.Module)
    execute_process(
        COMMAND "${Python_EXECUTABLE}" -m nanobind --cmake_dir
        OUTPUT_STRIP_TRAILING_WHITESPACE
        OUTPUT_VARIABLE nanobind_ROOT
        RESULT_VARIABLE nanobind_FIND_RC
    )
    if(nanobind_FIND_RC EQUAL 0)
        find_package(nanobind CONFIG REQUIRED)
    else()
        include(FetchContent)
        FetchContent_Declare(
            nanobind
            GIT_REPOSITORY https://github.com/wjakob/nanobind.git
            GIT_TAG v2.4.0
        )
        FetchContent_MakeAvailable(nanobind)
    endif()

    nanobind_add_module(_core NB_STATIC cpp/src/bindings.cpp)
    target_link_libraries(_core PRIVATE faultq_core)
    install(TARGETS _core LIBRARY DESTINATION faultq)
endif()

# ---------------------------------------------------------------------------
# C++ Unit Tests (GoogleTest)
# ---------------------------------------------------------------------------
if(FAULTQ_BUILD_TESTS)
    include(CTest)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(faultq_tests
        cpp/tests/test_ir.cpp
    )
    target_link_libraries(faultq_tests PRIVATE faultq_core GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(faultq_tests)
endif()

# ---------------------------------------------------------------------------
# C++ Microbenchmarks (Google Benchmark)
# ---------------------------------------------------------------------------
if(FAULTQ_BUILD_BENCHMARKS)
    include(FetchContent)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googlebenchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.9.1
    )
    FetchContent_MakeAvailable(googlebenchmark)

    add_executable(faultq_benchmarks
        cpp/benchmarks/bench_ir.cpp
    )
    target_link_libraries(faultq_benchmarks PRIVATE faultq_core benchmark::benchmark_main)
endif()
