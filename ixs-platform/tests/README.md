Initial tests are in ../tests/test_main.cpp.


## Installed-package consumer smoke test

After installing the project, configure and build the fixture in `tests/package_consumer` with the install prefix:

```sh
cmake -S tests/package_consumer -B build-consumer -DCMAKE_PREFIX_PATH=./sdk-install
cmake --build build-consumer --parallel
```

This verifies that the exported CMake targets and installed public headers can be consumed by an independent project. It does not validate IZS64 runtime services.
