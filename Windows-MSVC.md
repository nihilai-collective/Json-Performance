# Json-Performance: Correctness Validation (AVX512)
Correctness validation of JSON libraries (Compiled and run on Windows 10.0.26100 using the MSVC 19.52.37032.0 compiler).  

Latest results: (Jan 01, 2027)
#### Here are the commits we used:
----
| Jsonifier: [951e1d3](https://github.com/nihilai-collective/Jsonifier/commit/951e1d3)  
| simdjson: [e14847559](https://github.com/simdjson/simdjson/commit/e14847559)  

#### Active Implementations:
| Library | Active Implementation |
| ------- | --------------------- |
| Jsonifier | `AVX512` |
| simdjson (stage-1) | `icelake` |

>> In these tests we are comparing the 'json structural tape' that each library generates during its 'stage-1' parsing. We read the simdjson tape straight out of upstream simdjson's internal `dom_parser_implementation` after `stage1()`, no fork or patch needed.  


----
### Bool Test Structural Comparison

All **100000** structurals across **100000** elements match between Jsonifier and simdjson . ✅


----
### Double Test Structural Comparison

All **100000** structurals across **100000** elements match between Jsonifier and simdjson . ✅


----
### Int64 Test Structural Comparison

All **100000** structurals across **100000** elements match between Jsonifier and simdjson . ✅


----
### String Test Structural Comparison

All **100000** structurals across **100000** elements match between Jsonifier and simdjson . ✅


----
### Uint64 Test Structural Comparison

All **100000** structurals across **100000** elements match between Jsonifier and simdjson . ✅


----
### Apache Builds Test (Minified) Structural Comparison

All **12364** structurals match between Jsonifier and simdjson . ✅


----
### Apache Builds Test (Prettified) Structural Comparison

All **12364** structurals match between Jsonifier and simdjson . ✅


----
### Canada Test (Minified) Structural Comparison

All **334373** structurals match between Jsonifier and simdjson . ✅


----
### Canada Test (Prettified) Structural Comparison

All **334373** structurals match between Jsonifier and simdjson . ✅


----
### CitmCatalog Test (Minified) Structural Comparison

All **135990** structurals match between Jsonifier and simdjson . ✅


----
### CitmCatalog Test (Prettified) Structural Comparison

All **135990** structurals match between Jsonifier and simdjson . ✅


----
### Discord Test (Minified) Structural Comparison

All **13015** structurals match between Jsonifier and simdjson . ✅


----
### Discord Test (Prettified) Structural Comparison

All **13015** structurals match between Jsonifier and simdjson . ✅


----
### Github Events Test (Minified) Structural Comparison

All **4656** structurals match between Jsonifier and simdjson . ✅


----
### Github Events Test (Prettified) Structural Comparison

All **4656** structurals match between Jsonifier and simdjson . ✅


----
### Google Maps Response Test (Minified) Structural Comparison

All **3117** structurals match between Jsonifier and simdjson . ✅


----
### Google Maps Response Test (Prettified) Structural Comparison

All **3117** structurals match between Jsonifier and simdjson . ✅


----
### Instruments Test (Minified) Structural Comparison

All **27173** structurals match between Jsonifier and simdjson . ✅


----
### Instruments Test (Prettified) Structural Comparison

All **27173** structurals match between Jsonifier and simdjson . ✅


----
### Marine IK Test (Minified) Structural Comparison

All **643012** structurals match between Jsonifier and simdjson . ✅


----
### Marine IK Test (Prettified) Structural Comparison

All **643012** structurals match between Jsonifier and simdjson . ✅


----
### Mesh Test (Minified) Structural Comparison

All **153274** structurals match between Jsonifier and simdjson . ✅


----
### Mesh Test (Prettified) Structural Comparison

All **153274** structurals match between Jsonifier and simdjson . ✅


----
### Semantic Scholar Test (Minified) Structural Comparison

All **709962** structurals match between Jsonifier and simdjson . ✅


----
### Semantic Scholar Test (Prettified) Structural Comparison

All **709962** structurals match between Jsonifier and simdjson . ✅


----
### Twitter Test (Minified) Structural Comparison

All **55263** structurals match between Jsonifier and simdjson . ✅


----
### Twitter Test (Prettified) Structural Comparison

All **55263** structurals match between Jsonifier and simdjson . ✅


----
### Update Center Test (Minified) Structural Comparison

All **63419** structurals match between Jsonifier and simdjson . ✅


----
### Update Center Test (Prettified) Structural Comparison

All **63419** structurals match between Jsonifier and simdjson . ✅

