cmake_minimum_required(VERSION 3.20)
project(ixs_installed_consumer LANGUAGES C CXX)
find_package(IXS CONFIG REQUIRED)
add_executable(ixs-installed-consumer main.cpp)
target_link_libraries(ixs-installed-consumer PRIVATE
    IXS::ixs IXS::izs64_headers ICZ::native IYS::native)
