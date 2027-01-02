# Json-Performance
Here's a few benchmarks on a few common operating system/compiler platforms. Although feel free to try it out on more and let us know if you do/what scores you get! Cheers! (Click each of the badges below to be taken to the respective benchmarks). Also we will add some instructions for building below.

----  

### The Libraries
- [Jsonifier](https://github.com/nihilai-collective/Jsonifier)
- [Glaze](https://github.com/stephenberry/glaze)
- [SimdJson](https://github.com/simdjson/simdjson)

----  

### The Branches
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (AVX2)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (NEON)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-neon-main)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main)
- [Serialization + Fused Single-Pass vs Two-Stage Parsing vs simdjson vs Glaze (SVE2, Pixel 10)](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-sve2-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (AVX2)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx2-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (NEON)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-neon-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-amd-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-intel-main)
- [Generic Parsing: Generic (Schema-Free) Parsing vs simdjson On Demand (SVE2, Pixel 10)](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-sve2-main)
- [Stage-1 Parsing (AVX2)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx2-main)
- [Stage-1 Parsing (NEON)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-neon-main)
- [Stage-1 Parsing (AVX512, AMD)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-amd-main)
- [Stage-1 Parsing (AVX512, Intel)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-intel-main)
- [Stage-1 Parsing (SVE2, Pixel 10)](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-sve2-main)
- [Correctness Validation (AVX2)](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-avx2-main)
- [Correctness Validation (NEON)](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-neon-main)
- [Correctness Validation (AVX512)](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-avx512-main)
- [Correctness Validation (SVE2, Pixel 10)](https://github.com/nihilai-collective/Json-Performance/tree/correctness-validation-sve2-main)

> *"Anytime someone comes to you with one benchmark? They have gamed that benchmark."*  
> — Matt Kulukundis, CppCon 2017

----  

<!-- average-throughput:start -->
### Average Throughput
Geometric mean throughput in MiB/s, higher is better. Within each table, every number covers the same tests. A library is left out of a row when it ran fewer than half of that row's tests.

**Full Suite, Read (192 tests)**

| Branch | Platform | CPU | Glaze | Jsonifier | Jsonifier (two-stage) | simdjson (ondemand) | simdjson (reflection) |
|---|---|---|---:|---:|---:|---:|---:|
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Linux-Clang | Intel Core i9-14900KF | 3,033 | 4,603 | 3,349 | 3,124 | - |
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Linux-GCC | Intel Core i9-14900KF | 2,973 | 4,661 | 3,421 | 2,977 | 3,052 |
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Windows-MSVC | Intel Core i9-14900KF | 2,167 | 3,280 | 2,534 | 1,902 | - |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Linux-Clang | AMD EPYC 9V45 96-Core Processor | 2,888 | 4,633 | 4,056 | 3,267 | - |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Linux-GCC | AMD EPYC 9V45 96-Core Processor | 2,818 | 4,641 | 4,028 | 3,262 | 3,387 |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Windows-MSVC | AMD EPYC 9V45 96-Core Processor | 1,722 | 2,644 | 2,333 | 1,710 | - |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Linux-Clang | Intel Xeon 6975P-C | 2,081 | 3,008 | 2,621 | 2,272 | - |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Linux-GCC | Intel Xeon 6975P-C | 2,024 | 2,942 | 2,565 | 2,184 | 2,300 |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Windows-MSVC | INTEL XEON PLATINUM 8573C | 1,222 | 1,859 | 1,609 | 1,185 | - |
| [benchmarking-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-neon-main) | macOS-Clang | Apple M1 (Virtual) | 1,676 | 2,412 | 1,930 | 1,673 | - |
| [benchmarking-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-neon-main) | macOS-GCC | Apple M1 (Virtual) | 1,595 | 2,337 | 1,877 | 1,498 | 1,593 |
| [benchmarking-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-sve2-main) | Android-Clang | Google Tensor G5 (Cortex-X4) | 1,569 | 1,599 | 1,965 | 1,531 | - |
| [benchmarking-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-sve2-main) | Android-GCC | Google Tensor G5 (Cortex-X4) | 2,140 | 1,883 | 2,373 | 1,858 | 1,884 |

**Full Suite, Write (106 tests)**

| Branch | Platform | CPU | Glaze | Jsonifier | simdjson (reflection) |
|---|---|---|---:|---:|---:|
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Linux-Clang | Intel Core i9-14900KF | 2,670 | 7,569 | - |
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Linux-GCC | Intel Core i9-14900KF | 3,318 | 8,026 | 1,719 |
| [benchmarking-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx2-main) | Windows-MSVC | Intel Core i9-14900KF | 2,560 | 5,726 | - |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Linux-Clang | AMD EPYC 9V45 96-Core Processor | 2,656 | 7,774 | - |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Linux-GCC | AMD EPYC 9V45 96-Core Processor | 3,031 | 8,206 | 1,731 |
| [benchmarking-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-amd-main) | Windows-MSVC | AMD EPYC 9V45 96-Core Processor | 1,881 | 4,703 | - |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Linux-Clang | Intel Xeon 6975P-C | 1,802 | 5,063 | - |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Linux-GCC | Intel Xeon 6975P-C | 2,192 | 5,188 | 1,190 |
| [benchmarking-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-avx512-intel-main) | Windows-MSVC | INTEL XEON PLATINUM 8573C | 1,356 | 3,096 | - |
| [benchmarking-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-neon-main) | macOS-Clang | Apple M1 (Virtual) | 1,796 | 5,263 | - |
| [benchmarking-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-neon-main) | macOS-GCC | Apple M1 (Virtual) | 1,699 | 5,609 | 1,175 |
| [benchmarking-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-sve2-main) | Android-Clang | Google Tensor G5 (Cortex-X4) | 1,436 | 3,836 | - |
| [benchmarking-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/benchmarking-sve2-main) | Android-GCC | Google Tensor G5 (Cortex-X4) | 1,999 | 5,977 | 1,286 |

**Generic Parsing (424 tests)**

| Branch | Platform | CPU | Jsonifier (generic) | simdjson (ondemand) |
|---|---|---|---:|---:|
| [generic-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx2-main) | Linux-Clang | Intel Core i9-14900KF | 2,543 | 1,949 |
| [generic-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx2-main) | Linux-GCC | Intel Core i9-14900KF | 2,597 | 2,022 |
| [generic-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx2-main) | Windows-MSVC | Intel Core i9-14900KF | 1,851 | 1,389 |
| [generic-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-amd-main) | Linux-Clang | AMD EPYC 9V45 96-Core Processor | 2,667 | 1,923 |
| [generic-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-amd-main) | Linux-GCC | AMD EPYC 9V45 96-Core Processor | 2,851 | 2,220 |
| [generic-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-amd-main) | Windows-MSVC | AMD EPYC 9V45 96-Core Processor | 1,941 | 1,259 |
| [generic-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-intel-main) | Linux-Clang | Intel Xeon 6975P-C | 1,900 | 1,456 |
| [generic-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-intel-main) | Linux-GCC | Intel Xeon 6975P-C | 1,885 | 1,491 |
| [generic-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-avx512-intel-main) | Windows-MSVC | INTEL XEON PLATINUM 8573C | 1,165 | 843 |
| [generic-parsing-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-neon-main) | macOS-Clang | Apple M1 (Virtual) | 1,594 | 1,110 |
| [generic-parsing-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-neon-main) | macOS-GCC | Apple M1 (Virtual) | 1,461 | 1,049 |
| [generic-parsing-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-sve2-main) | Android-Clang | Google Tensor G5 (Cortex-X4) | 1,380 | 1,033 |
| [generic-parsing-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/generic-parsing-sve2-main) | Android-GCC | Google Tensor G5 (Cortex-X4) | 1,676 | 1,316 |

**Stage-1 Parsing (29 tests)**

| Branch | Platform | CPU | Jsonifier (stage-1) | simdjson (stage-1) |
|---|---|---|---:|---:|
| [stage-1-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx2-main) | Linux-Clang | Intel Core i9-14900KF | 9,717 | 8,375 |
| [stage-1-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx2-main) | Linux-GCC | Intel Core i9-14900KF | 10,056 | 8,156 |
| [stage-1-parsing-avx2-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx2-main) | Windows-MSVC | Intel Core i9-14900KF | 9,060 | 7,286 |
| [stage-1-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-amd-main) | Linux-Clang | AMD EPYC 9V45 96-Core Processor | 15,939 | 12,459 |
| [stage-1-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-amd-main) | Linux-GCC | AMD EPYC 9V45 96-Core Processor | 15,532 | 10,896 |
| [stage-1-parsing-avx512-amd-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-amd-main) | Windows-MSVC | AMD EPYC 9V45 96-Core Processor | 14,081 | 10,111 |
| [stage-1-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-intel-main) | Linux-Clang | Intel Xeon 6975P-C | 11,517 | 9,155 |
| [stage-1-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-intel-main) | Linux-GCC | Intel Xeon 6975P-C | 10,869 | 8,067 |
| [stage-1-parsing-avx512-intel-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-avx512-intel-main) | Windows-MSVC | INTEL XEON PLATINUM 8573C | 8,010 | 6,312 |
| [stage-1-parsing-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-neon-main) | macOS-Clang | Apple M1 (Virtual) | 4,085 | 3,160 |
| [stage-1-parsing-neon-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-neon-main) | macOS-GCC | Apple M1 (Virtual) | 4,470 | 3,585 |
| [stage-1-parsing-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-sve2-main) | Android-Clang | Google Tensor G5 (Cortex-X4) | 5,094 | 3,883 |
| [stage-1-parsing-sve2-main](https://github.com/nihilai-collective/Json-Performance/tree/stage-1-parsing-sve2-main) | Android-GCC | Google Tensor G5 (Cortex-X4) | 5,177 | 4,308 |

----  
<!-- average-throughput:end -->

### By OS/Compiler:
[![Android/Clang](https://img.shields.io/badge/Android-Clang-blue?style=plastic&logo=android&logoColor=green)](/Android-Clang.md)  
[![Android/GCC](https://img.shields.io/badge/Android-GCC-blue?style=plastic&logo=android&logoColor=green)](/Android-GCC.md)  

----  

### Pre-requisites:
1. CMake 3.18 or later.
2. A C++20 compliant compiler.
3. Python3 and Seaborn for generating the graphs.

----  

### Build Instructions:
1. Clone the repo.
2. Cd into the repo's folder and enter `cmake -S . -B ./Build -DCMAKE_BUILD_TYPE=RELEASE_OR_DEBUG -DCMAKE_CXX_COMPILER=PATH_TO_COMPILER_EXECUTABLE` (NOTE: Optionally set a manual installation path by setting `-DCMAKE_INSTALL_PREFIX=CUSTOM_INSTALLATION_PATH`)
3. Then enter `cmake --build ./Build --config=RELEASE_OR_DEBUG`
4. Then enter `cmake --install ./Build`
5. Run the executable from wherever it was installed to!

----  

### How This Branch Was Built:
---
- Device: Google Pixel 10 (Tensor G5), Android 16, pinned to its one Cortex-X4 core with `taskset 80`, over adb.
- Compiler: Clang 23.1.6, against the sysroot, libc++ and runtime libraries of Android NDK r28c, for API level 35.
- `android/toolchain.cmake` wraps the NDK's own toolchain file to swap in that compiler (`-DJP_ANDROID_COMPILER=... -DANDROID_NDK_ROOT=...`).
- `android/bionic_shim.hpp` is force-included, because Bionic has no `pthread_getaffinity_np`.
- CMake can't run our CPU detector on the build machine, so its output from the phone is passed in through `VOIDED_HW_CPU_DETECTOR_OUTPUT`.
- `JSON_PERFORMANCE_TEST_BASE_PATH` is the folder on the phone that holds `json/`.
- GCC: 16.2.0, from Ubuntu's `g++-16-aarch64-linux-gnu`, as a static binary (`android/toolchain_gcc.cmake`, with `android/glibc_shim` on the include path and `unistd.h` force-included).
- Android's NDK has no GCC, so those binaries carry glibc and libstdc++ where the Clang ones use Bionic and libc++. Comparing libraries within one compiler is like for like; comparing GCC with Clang also compares the two C libraries.

#### Note:
These benchmarks were executed using the CPU benchmark library [benchmarksuite](https://github.com/nihilai-collective/benchmarksuite).  
All JSON data used in these benchmarks was pulled from our [Jsonifier-Data](https://github.com/nihilai-collective/Jsonifier-Data) repo. 
