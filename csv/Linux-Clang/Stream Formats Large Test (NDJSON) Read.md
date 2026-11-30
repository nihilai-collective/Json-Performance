
----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 19500 | 0.105455 | 5074.86ms | 16197086 | 80 | 5.58249e+07 | 792142 | 0.141586 | 0.258809 | 1.17036 | 0.0705008 | 6.03534e-05 | 0.0157049 | 0.00128457 | 1(Win) | true |
| simdjson (ondemand) | 16970.9 | 0.169744 | 5867.63ms | 16197086 | 320 | 7.63837e+08 | 910189 | 1.05238 | 0.297392 | 1.26118 | 0.0746861 | 0.00011107 | 0.0157334 | 0.00111566 | 2(Loss) | true |
