cmake_minimum_required(VERSION 3.20)
project(ixs_package_consumer LANGUAGES C CXX)
find_package(IXS CONFIG REQUIRED)
add_executable(ixs-package-consumer main.cpp)
target_link_libraries(ixs-package-consumer PRIVATE
    IXS::ixs IXS::izs64_headers IXS::icz_headers IXS::iys_headers)
