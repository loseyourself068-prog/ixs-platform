cmake_minimum_required(VERSION 3.20)
project(IXS VERSION 0.3.0 LANGUAGES C CXX)

option(IXS_BUILD_TOOLS "Build IXS command-line tools" ON)
option(IXS_BUILD_TESTS "Build IXS tests" ON)
option(IXS_BUILD_EXAMPLES "Build SDK examples" ON)
option(IXS_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer (Clang/GCC)" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(IXS_ENABLE_SANITIZERS)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    else()
        message(FATAL_ERROR "IXS_ENABLE_SANITIZERS requires GCC or Clang")
    endif()
endif()

find_package(OpenSSL REQUIRED COMPONENTS Crypto)
find_package(ZLIB REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(JSONC REQUIRED IMPORTED_TARGET json-c)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(ixs STATIC
    src/core/error.cpp
    src/core/byte_reader.cpp
    src/core/checked_math.cpp
    src/core/file_io.cpp
    src/core/terminal.cpp
    src/core/policy.cpp
    src/format/header.cpp
    src/format/section.cpp
    src/format/manifest.cpp
    src/format/imports.cpp
    src/format/signature.cpp
    src/format/image.cpp
    src/format/builder.cpp
    src/memory/image_layout.cpp
    src/memory/relocation.cpp
    src/memory/mapped_image.cpp
    src/security/crc32.cpp
    src/security/sha512.cpp
    src/security/ed25519.cpp
    src/security/verifier.cpp
    src/security/key_store.cpp
    src/imports/symbol.cpp
    src/imports/resolver.cpp
    src/architecture/architecture.cpp
    src/api/runtime.cpp
    src/runtime/process.cpp
    src/izs64/runtime.cpp
    src/izs64/crypto.cpp
    src/widget/widget_manifest.cpp
    src/widget/widget_policy.cpp
    src/widget/widget_registry.cpp
    src/widget/widget_runtime.cpp
    src/platform/platform_sync.cpp
    src/platform/izs64_platform_api.cpp
    src/containers/native_envelope.cpp
    src/containers/native_containers.cpp
    src/tools/inspect.cpp
)
target_include_directories(ixs PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/sdk/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_link_libraries(ixs PUBLIC OpenSSL::Crypto ZLIB::ZLIB PkgConfig::JSONC)
target_compile_features(ixs PUBLIC cxx_std_20)

# Public IZS64 C ABI headers. Only the explicitly documented host-runtime
# subset is implemented by the ixs library; the wider OS service catalogue is
# declaration-only and must not be mistaken for live services.
add_library(izs64_headers INTERFACE)
add_library(IZS64::headers ALIAS izs64_headers)
target_include_directories(izs64_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/sdk/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

# C metadata headers are interface-only. Native ICZ/IYS package operations
# are implemented by ixs/native_containers.hpp in the main host library.
add_library(icz_headers INTERFACE)
add_library(ICZ::headers ALIAS icz_headers)
target_include_directories(icz_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/sdk/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
add_library(iys_headers INTERFACE)
add_library(IYS::headers ALIAS iys_headers)
target_include_directories(iys_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/sdk/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

# Convenient component targets for the implemented native package APIs.
add_library(icz_native INTERFACE)
add_library(ICZ::native ALIAS icz_native)
target_link_libraries(icz_native INTERFACE ixs icz_headers)
add_library(iys_native INTERFACE)
add_library(IYS::native ALIAS iys_native)
target_link_libraries(iys_native INTERFACE ixs iys_headers)

if(MSVC)
    target_compile_options(ixs PRIVATE /W4 /permissive-)
else()
    target_compile_options(ixs PRIVATE -Wall -Wextra -Wpedantic -Wconversion)
endif()

if(IXS_BUILD_TOOLS)
    add_executable(ixs-inspect tools/ixs-inspect.cpp)
    target_link_libraries(ixs-inspect PRIVATE ixs)
    add_executable(ixs-verify tools/ixs-verify.cpp)
    target_link_libraries(ixs-verify PRIVATE ixs)
    add_executable(ixs-pack tools/ixs-pack.cpp)
    target_link_libraries(ixs-pack PRIVATE ixs)
    add_executable(ixs-keygen tools/ixs-keygen.cpp)
    target_link_libraries(ixs-keygen PRIVATE ixs)
    add_executable(ixs-sign tools/ixs-sign.cpp)
    target_link_libraries(ixs-sign PRIVATE ixs)
endif()


if(IXS_BUILD_EXAMPLES)
    add_executable(ixs-example-build-image sdk/examples/cpp/build_image.cpp)
    target_link_libraries(ixs-example-build-image PRIVATE ixs)
    add_executable(izs64-example-c sdk/examples/c/api_surface.c)
    target_link_libraries(izs64-example-c PRIVATE izs64_headers)
    set_target_properties(izs64-example-c PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
endif()

if(IXS_BUILD_TESTS)
    enable_testing()
    add_executable(izs64-header-check-c sdk/tests/izs64_header_check.c)
    target_link_libraries(izs64-header-check-c PRIVATE izs64_headers)
    set_target_properties(izs64-header-check-c PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
    add_test(NAME izs64-c-header-tests COMMAND izs64-header-check-c)

    add_executable(izs64-header-check-cpp sdk/tests/izs64_header_check.cpp)
    target_link_libraries(izs64-header-check-cpp PRIVATE izs64_headers)
    target_compile_features(izs64-header-check-cpp PRIVATE cxx_std_20)
    add_test(NAME izs64-cpp-header-tests COMMAND izs64-header-check-cpp)
    add_executable(adobe-izs64-header-check-c sdk/tests/adobe_header_check.c)
    target_link_libraries(adobe-izs64-header-check-c PRIVATE izs64_headers)
    set_target_properties(adobe-izs64-header-check-c PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
    add_test(NAME adobe-izs64-c-header-tests COMMAND adobe-izs64-header-check-c)
    add_executable(adobe-izs64-header-check-cpp sdk/tests/adobe_header_check.cpp)
    target_link_libraries(adobe-izs64-header-check-cpp PRIVATE izs64_headers)
    target_compile_features(adobe-izs64-header-check-cpp PRIVATE cxx_std_20)
    add_test(NAME adobe-izs64-cpp-header-tests COMMAND adobe-izs64-header-check-cpp)

    add_executable(icz-iys-header-check sdk/tests/format_header_check.c)
    target_link_libraries(icz-iys-header-check PRIVATE icz_headers iys_headers)
    set_target_properties(icz-iys-header-check PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)
    add_test(NAME icz-iys-c-header-tests COMMAND icz-iys-header-check)
    add_executable(icz-iys-header-check-cpp sdk/tests/format_header_check.cpp)
    target_link_libraries(icz-iys-header-check-cpp PRIVATE icz_headers iys_headers)
    target_compile_features(icz-iys-header-check-cpp PRIVATE cxx_std_20)
    add_test(NAME icz-iys-cpp-header-tests COMMAND icz-iys-header-check-cpp)
    add_executable(izs64-runtime-tests tests/test_izs64_runtime.cpp)
    target_link_libraries(izs64-runtime-tests PRIVATE ixs)
    add_test(NAME izs64-runtime-tests COMMAND izs64-runtime-tests)
    add_executable(ixs-tests tests/test_main.cpp)
    target_link_libraries(ixs-tests PRIVATE ixs)
    add_executable(ixs-adversarial-tests tests/test_adversarial.cpp)
    target_link_libraries(ixs-adversarial-tests PRIVATE ixs)
    add_test(NAME ixs-adversarial-tests COMMAND ixs-adversarial-tests)
    add_executable(ixs-process-runtime-tests tests/test_process_runtime.cpp)
    target_link_libraries(ixs-process-runtime-tests PRIVATE ixs)
    add_test(NAME ixs-process-runtime-tests COMMAND ixs-process-runtime-tests)
    add_executable(ixs-property-tests tests/test_properties.cpp)
    add_executable(ixs-platform-container-tests tests/test_platform_containers.cpp)
    target_link_libraries(ixs-platform-container-tests PRIVATE ixs)
    add_test(NAME ixs-platform-container-tests COMMAND ixs-platform-container-tests)
    target_link_libraries(ixs-property-tests PRIVATE ixs)
    add_test(NAME ixs-property-tests COMMAND ixs-property-tests)
    add_test(NAME ixs-terminal-tests COMMAND ixs-tests terminal)
    foreach(suite format builder security widget runtime malformed relocation imports manifest io)
        add_test(NAME ixs-${suite}-tests COMMAND ixs-tests ${suite})
    endforeach()
endif()


# Installable host SDK package.
install(TARGETS ixs EXPORT IXSTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ixs DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY sdk/include/izs64 DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS izs64_headers icz_headers iys_headers EXPORT IXSTargets)
install(DIRECTORY sdk/include/icz DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY sdk/include/iys DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
if(IXS_BUILD_TOOLS)
    install(TARGETS ixs-inspect ixs-verify ixs-pack ixs-keygen ixs-sign
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
endif()
install(EXPORT IXSTargets FILE IXSTargets.cmake NAMESPACE IXS::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/IXS)
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/sdk/cmake/IXSConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/IXSConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/IXS)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/IXSConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/IXSConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/IXSConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/IXS)
