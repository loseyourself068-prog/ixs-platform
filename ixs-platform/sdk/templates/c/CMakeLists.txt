cmake_minimum_required(VERSION 3.20)
project(my_izs64_app C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# IZS64 declarations are available as headers. Linking requires an IZS64
# runtime implementation for the target XISS system.
add_executable(my_izs64_app main.c)
target_include_directories(my_izs64_app PRIVATE "${IZS64_SDK_INCLUDE_DIR}")
