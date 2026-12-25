# Json-Performance
Here's a few benchmarks on a few common operating system/compiler platforms. Although feel free to try it out on more and let us know if you do/what scores you get! Cheers! (Click each of the badges below to be taken to the respective benchmarks). Also we will add some instructions for building below.

### The Libraries
- [Jsonifier](https://github.com/nihilai-collective/Jsonifier)
- [Glaze](https://github.com/stephenberry/glaze)
- [SimdJson](https://github.com/simdjson/simdjson)

### The Branches
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze](https://github.com/nihilai-collective/Json-Performance/)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-amd-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-intel-main)
- [Stage-1 Parsing](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-main)
- [Stage-1 Parsing (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-amd-main)
- [Stage-1 Parsing (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-intel-main)
- [Correctness Validation](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-main)
- [Correctness Validation (AVX512)](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-avx512-main)

> *"Anytime someone comes to you with one benchmark? They have gamed that benchmark."*  
> — Matt Kulukundis, CppCon 2017

### By OS/Compiler:
----  
[![Linux/Clang](https://img.shields.io/badge/Linux-Clang-blue?style=plastic&logo=linux&logoColor=green)](/Linux-Clang.md)  
[![Linux/GCC](https://img.shields.io/badge/Linux-GCC-blue?style=plastic&logo=linux&logoColor=green)](/Linux-GCC.md)  
[![macOS/Clang](https://img.shields.io/badge/macOS-Clang-blue?style=plastic&logo=apple&logoColor=green)](/macOS-Clang.md)  
[![macOS/GCC](https://img.shields.io/badge/macOS-GCC-blue?style=plastic&logo=apple&logoColor=green)](/macOS-GCC.md)  
[![Windows/MSVC](https://img.shields.io/badge/Windows-MSVC-blue?style=plastic&logo=Microsoft&logoColor=green)](/Windows-MSVC.md)  

### Pre-requisites:
---
1. CMake 3.18 or later.
2. A C++20 compliant compiler.
3. Python3 and Seaborn for generating the graphs.

### Build Instructions:
---
1. Clone the repo.
2. Cd into the repo's folder and enter `cmake -S . -B ./Build -DCMAKE_BUILD_TYPE=RELEASE_OR_DEBUG -DCMAKE_CXX_COMPILER=PATH_TO_COMPILER_EXECUTABLE` (NOTE: Optionally set a manual installation path by setting `-DCMAKE_INSTALL_PREFIX=CUSTOM_INSTALLATION_PATH`)
3. Then enter `cmake --build ./Build --config=RELEASE_OR_DEBUG`
4. Then enter `cmake --install ./Build`
5. Run the executable from wherever it was installed to!

#### Note:
These benchmarks were executed using the CPU benchmark library [benchmarksuite](https://github.com/nihilai-collective/benchmarksuite)
