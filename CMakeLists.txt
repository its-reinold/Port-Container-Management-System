cmake_minimum_required(VERSION 3.16)
project(PortContainerManagementSystem VERSION 1.0.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PORT_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(PORT_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" ON)

function(port_configure_target target_name)
    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4 /permissive-)
        if(PORT_WARNINGS_AS_ERRORS)
            target_compile_options(${target_name} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target_name} PRIVATE -Wall -Wextra -Wpedantic -Wshadow)
        if(PORT_WARNINGS_AS_ERRORS)
            target_compile_options(${target_name} PRIVATE -Werror)
        endif()
        if(PORT_ENABLE_SANITIZERS)
            target_compile_options(${target_name} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
            target_link_options(${target_name} PRIVATE -fsanitize=address,undefined)
        endif()
    endif()
endfunction()

add_library(port_core
    src/application.cpp
    src/application_ships.cpp
    src/application_containers.cpp
    src/application_transactions.cpp
    src/application_reports.cpp
    src/application_bst.cpp
    src/application_audit.cpp
    src/bst.cpp
    src/input.cpp
    src/mll.cpp
    src/validation.cpp
)
target_include_directories(port_core PUBLIC include)
port_configure_target(port_core)

add_executable(port_console src/main.cpp)
target_link_libraries(port_console PRIVATE port_core)
port_configure_target(port_console)

include(CTest)
if(BUILD_TESTING)
    add_executable(port_self_test tests/self_test.cpp)
    target_link_libraries(port_self_test PRIVATE port_core)
    port_configure_target(port_self_test)
    add_test(NAME port_self_test COMMAND port_self_test)
endif()
