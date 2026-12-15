# Contributing to IXS Platform

Thank you for considering a contribution.

## Before opening a change

- Keep format and ABI changes explicit and documented.
- Do not describe declaration-only APIs as implemented services.
- Preserve bounded parsing, checked arithmetic, and fail-closed validation behavior.
- Add tests for valid inputs, malformed inputs, boundary values, and failure paths.
- Keep architecture support claims limited to the implementations actually present.
- Record third-party dependencies and their licenses; do not vendor code without its license notice.

## Build and test

Requirements: CMake 3.20+, C11/C++20 compilers, OpenSSL 3.x, and Python 3 for the ICZ/IYS reference tests.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
python3 sdk/tests/test_container.py
```

For SDK package changes, also install and build the independent consumer fixture:

```sh
cmake --install build --prefix ./sdk-install
cmake -S tests/package_consumer -B build-consumer -DCMAKE_PREFIX_PATH=./sdk-install
cmake --build build-consumer --parallel
```

## Pull requests

Include a concise description, the affected format/API areas, test commands and results, compatibility impact, and any known limitations. Do not mark a feature complete if it only adds declarations or design documentation.

## License

By contributing, you agree that your contribution is offered under the repository's GPL-2.0-or-later license, unless a different arrangement is explicitly agreed in writing.
