# Building HUSH

## Requirements

- CMake 3.20 or newer.
- A C++20 compiler.
- Threads support.
- Optional: ALSA development headers/libraries on Linux.
- Optional: Qt 6 Widgets development package.

Dependencies must already be installed. The project build must not download or bootstrap dependencies.

## Core-only build

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DHUSH_BUILD_TESTS=ON -DHUSH_ENABLE_ALSA=OFF -DHUSH_BUILD_GUI=OFF
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

## Optional ALSA host

Install the system ALSA development package before configuring.

```sh
cmake -S . -B build-alsa -DCMAKE_BUILD_TYPE=Release -DHUSH_BUILD_TESTS=ON -DHUSH_ENABLE_ALSA=ON
cmake --build build-alsa --parallel 2
ctest --test-dir build-alsa --output-on-failure
```

The ALSA host is Linux-only and opens the configured default capture/playback devices when explicitly run. A successful build does not verify physical device behavior.

## Optional Qt 6 mixer

Install Qt 6 Widgets before configuring.

```sh
cmake -S . -B build-gui -DCMAKE_BUILD_TYPE=Release -DHUSH_BUILD_TESTS=ON -DHUSH_BUILD_GUI=ON
cmake --build build-gui --parallel 2
ctest --test-dir build-gui --output-on-failure
```

## Combined Qt + ALSA

```sh
cmake -S . -B build-gui-alsa -DCMAKE_BUILD_TYPE=Release -DHUSH_BUILD_TESTS=ON -DHUSH_BUILD_GUI=ON -DHUSH_ENABLE_ALSA=ON
cmake --build build-gui-alsa --parallel 2
ctest --test-dir build-gui-alsa --output-on-failure
```

## Sanitizers

The CI workflow defines AddressSanitizer and ThreadSanitizer builds on supported Linux runners. Example ASan configuration:

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug -DHUSH_BUILD_TESTS=ON -DCMAKE_CXX_FLAGS="-fsanitize=address -fno-omit-frame-pointer" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address"
cmake --build build-asan --parallel 2
ctest --test-dir build-asan --output-on-failure
```

These commands are instructions, not evidence of a local run. Validation for this branch is NOT RUN until a corresponding CI run completes.
