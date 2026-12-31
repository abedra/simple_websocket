# simple_websocket agent guidelines

## Project context

A small header-only C++20 library providing an algebraic data type for parsing
WebSocket frames, with optional Poco helpers. See `README.md` for usage.

- `simple_websocket.hpp`: the whole library
- `test/SimpleWebSocketTests.cpp`: Catch2 tests
- `cmake/`: fetches Poco and Catch2, and defines the test target
- `example/`: separate CMake client project and a Node server (`example/server/`)
- `.github/workflows/cmake.yml`: CI builds and tests with GCC and Clang

## Build and checks

From the repository root (CMake 3.20 or newer; configuring downloads Poco and
Catch2):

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

## Pitfalls

- The test target builds with `-Wall -Werror`.
- The Poco helpers are compiled only when `<Poco/Net/WebSocket.h>` is found
  (`__has_include`).
- The example does not use the local header: it fetches the `v0.0.10` tag (see
  `example/cmake/simple_websocket.cmake`). It also pins a different Poco release
  than `cmake/poco.cmake`.
- `Poco::Wrapper::receive` returns a `std::span` into a local buffer, which
  dangles once the function returns.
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
