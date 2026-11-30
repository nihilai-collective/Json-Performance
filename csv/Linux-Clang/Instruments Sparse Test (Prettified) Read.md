
----
### Instruments Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6894.36 | 0.0350616 | 3269.74ms | 183677 | 640 | 50788.5 | 25407.4 | 0.0475643 | 0.733835 | 3.79845 | 0.534003 | 0.000536684 | 2.61158e-06 | 1.02081e-06 | 1(Win) | true |
| simdjson (ondemand) | 6115.88 | 0.0899028 | 3605.31ms | 183677 | 320 | 212172 | 28641.5 | 0.0137238 | 0.827279 | 4.09506 | 0.472917 | 0.00110165 | 1.6333e-06 | 6.97556e-07 | 2(Loss) | true |
