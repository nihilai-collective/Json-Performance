
----
### Random Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2447.04 | 0.0455348 | 7447.7ms | 728486 | 640 | 1.06961e+07 | 283909 | 0.104726 | 2.06979 | 10.1125 | 1.84351 | 0.0034113 | 0.00561928 | 1.34011e-05 | 1(Win) | true |
| simdjson (ondemand) | 2066.95 | 0.0891473 | 8788.49ms | 728486 | 640 | 5.74616e+07 | 336117 | 0.0749149 | 2.43498 | 11.0851 | 1.81958 | 0.00651641 | 0.012056 | 1.19983e-05 | 2(Loss) | true |
