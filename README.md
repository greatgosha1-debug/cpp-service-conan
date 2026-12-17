# cpp-service-conan

A small C++17 library and executable that demonstrate a clean Conan 2 packaging boundary. The package exposes a deterministic service-status formatter and includes a consumer-style `test_package`.

The sample is newly authored and self-contained. It has no external library dependency, remote endpoint, credential, generator hook, publishing step, or Git automation.

## Prerequisites

For the normal build:

- CMake 3.20 or newer
- A C++17 compiler

For the package-consumer check:

- Conan 2

## Build and test with CMake

The normal source-tree build includes the standalone example and the local CTest smoke test.

```powershell
cmake -S . -B build
cmake --build build --config Release
cd build
ctest -C Release --output-on-failure
cd ..
```

Run the example on Windows with a Visual Studio generator:

```powershell
.\build\Release\service_status_example.exe
```

On a single-configuration generator:

```sh
./build/service_status_example
```

Expected output:

```text
service=sample-service state=ready detail=offline Conan package demo
```

## Verify the Conan package offline

The recipe declares no dependencies or remotes. After Conan 2 is installed, create a local profile and build the package without contacting a remote:

```powershell
conan profile detect --force
conan create . -s build_type=Release -s compiler.cppstd=17 --build=missing --no-remote
```

The explicit `compiler.cppstd=17` keeps the package ID truthful even when profile detection chooses an older compiler default. The Conan package build compiles only the library; Conan then compiles and runs `test_package` as a separate C++17 consumer.

Expected consumer output:

```text
service=package-consumer state=ready detail=local test_package
```

## Safety scope

- No network or database code
- No third-party package dependency
- No remote configuration or upload command
- No hooks, auto-commits, CI workflows, or generated credentials
- Synthetic output only

## License

Licensed under the MIT License. See `LICENSE`.

