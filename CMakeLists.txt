cmake_minimum_required(VERSION 3.15)
set(PROJECT cadsr)
project(${PROJECT})

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" ARCH)

if(ARCH MATCHES "^(x86_64|amd64|x64)$")
  set(SIMD_SRCS src/simd_x86_64.c)
else()
  message(FATAL_ERROR "Unsupported architecture: ${CMAKE_SYSTEM_PROCESSOR}")
endif()


add_library(${PROJECT} STATIC
  src/adsr.c
  src/oscillator.c
  ${SIMD_SRCS}
)

target_compile_options(${PROJECT} PUBLIC -mavx)

add_executable(${PROJECT}-test
  src/test.c
)

target_include_directories(${PROJECT} PUBLIC include)
target_link_libraries(${PROJECT} PUBLIC m)
target_link_libraries(${PROJECT}-test PRIVATE ${PROJECT})
