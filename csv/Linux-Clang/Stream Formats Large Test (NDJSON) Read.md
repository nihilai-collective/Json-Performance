
----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 19846.8 | 0.0825997 | 10054.7ms | 16197086 | 80 | 3.3063e+07 | 778300 | 0.237614 | 0.254214 | 1.17036 | 0.0705007 | 5.75204e-05 | 0.0157076 | 0.000781006 | 1(Win) | true |
| simdjson (ondemand) | 16941.5 | 0.366828 | 5707.19ms | 16197086 | 30 | 3.35596e+08 | 911769 | 0.428394 | 0.299216 | 1.26023 | 0.0744746 | 9.86144e-05 | 0.0157295 | 0.00112956 | 2(Loss) | true |
