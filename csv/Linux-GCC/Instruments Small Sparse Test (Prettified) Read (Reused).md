
----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7487.51 | 0.102049 | 814.552ms | 7932 | 1280 | 1360.56 | 1010.29 | 0.00873899 | 0.714161 | 3.35527 | 0.428013 | 0.000511476 | 1.24102e-05 | 9.84934e-08 | 1(Win) | true |
| simdjson (ondemand) | 6943.95 | 0.125672 | 828.191ms | 7932 | 1280 | 2399.05 | 1089.37 | 0.289779 | 0.761895 | 3.66894 | 0.397756 | 0.00067271 | 1.13267e-05 | 1.4774e-06 | 2(Loss) | true |
