# simple_websocket agent guidelines

## Project context

A small header-only C++20 library providing an algebraic data type for parsing
WebSocket frames, with optional Poco helpers. See `README.md` for usage.

- `simple_websocket.hpp`: the whole library
- `test/SimpleWebSocketTests.cpp`: Catch2 tests
- `cmake/`: fetches Poco and Catch2, and defines the test target
- `example/`: separate CMake client project and a Node server (`example/server/`)
- `.github/workflows/cmake.yml`: CI builds and tests with GCC and Clang (see
  "Compilers and CI")

## Build and checks

From the repository root (CMake 3.26 or newer and the OpenSSL development files;
configuring downloads Poco and Catch2):

```shell
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

Example, per `example/README.md`: run `npm install` and `node index.js` in
`example/server/`, then in `example/`:

```shell
cmake -Bbuild -H.
cmake --build build
./build/example
```

## Compilers and CI

Supported compilers are GCC 12 or newer and Clang 16 or newer. CI runs on pushes
and pull requests to `master`:

- `ubuntu-24.04`: GCC 12, 13, 14 and Clang 16, 17, 18
- `ubuntu-26.04`: GCC 15 and Clang 20, 21, 22
- a `gcc:16` container on `ubuntu-24.04`, which builds OpenSSL 4.1.1 from source
  into `/opt/openssl` and checks that the test binary loads it

The matrix jobs use the compilers preinstalled on the runner images. CI does not
build the example.

## Pitfalls

- The test target builds with `-Wall -Werror`.
- The Poco helpers are compiled only when `<Poco/Net/WebSocket.h>` is found
  (`__has_include`).
- The example does not use the local header: it fetches the `v0.0.10` tag (see
  `example/cmake/simple_websocket.cmake`). `example/cmake/poco.cmake` and
  `cmake/poco.cmake` pin the same Poco release (1.15.4); change them together.
- The fetched tag adds its own test target to the example build. To build only
  the example, use `cmake --build build --target example`.
- Poco sends executables to `bin/`. The test and example targets override this,
  so they stay at the top of the build directory.
- `fromPoco` matches exact flag values with FIN set; anything else becomes
  `UndefinedFrame`.

## Maintaining agent instructions

This file is the shared repository guidance. Keep tool-specific instruction
files focused on loading or referring to these guidelines so that assistants
receive consistent instructions.

The full set of AI rules files is:

- `AGENTS.md`
- `CLAUDE.md`
- `GEMINI.md`
- `.github/copilot-instructions.md`
- `.amazonq/rules/project.md`
- `.aider.conf.yml`

Whenever asked to add or update AI rules files, cover the full set.
