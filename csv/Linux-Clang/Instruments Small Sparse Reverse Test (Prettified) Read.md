
----
### Instruments Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4760.41 | 0.0386997 | 872.057ms | 7932 | 1280 | 484.064 | 1589.05 | 0.19591 | 1.11508 | 4.95651 | 0.825769 | 0.00110283 | 2.56083e-05 | 8.47044e-06 | 1(Win) | true |
| simdjson (ondemand) | 3832.65 | 0.180582 | 909.279ms | 7932 | 320 | 4065.05 | 1973.71 | 0.00886575 | 1.37083 | 6.23588 | 0.916163 | 0.00135291 | 2.52143e-05 | 3.93974e-07 | 2(Loss) | true |
