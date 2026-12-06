
----
### Instruments Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3561.09 | 0.0173042 | 3624.36ms | 108313 | 4890 | 123198 | 29006.6 | 0.120726 | 1.44024 | 7.98288 | 1.44889 | 0.000866979 | 3.18889e-06 | 5.43755e-07 | 1(Win) | true |
| simdjson (ondemand) | 2608.39 | 0.0423661 | 4708.67ms | 108313 | 1280 | 360300 | 39601.2 | 0.187732 | 1.95919 | 10.3283 | 1.59122 | 0.00312842 | 7.95582e-06 | 4.79657e-06 | 2(Loss) | true |
