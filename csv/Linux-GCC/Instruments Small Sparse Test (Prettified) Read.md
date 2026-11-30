
----
### Instruments Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6949.73 | 0.185517 | 822.42ms | 7932 | 30 | 122.326 | 1088.47 | 0.0244933 | 0.769243 | 3.49962 | 0.461548 | 0.00066818 | 8.40477e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6489.79 | 0.0546782 | 831.389ms | 7932 | 4890 | 1986.28 | 1165.61 | 0.0196659 | 0.808905 | 3.82161 | 0.432048 | 0.000601251 | 1.24267e-05 | 2.93909e-06 | 2(Loss) | true |
