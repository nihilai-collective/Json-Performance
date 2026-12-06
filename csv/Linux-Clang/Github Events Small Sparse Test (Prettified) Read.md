
----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5124.12 | 0.12187 | 750.49ms | 2158 | 4890 | 1171.57 | 401.635 | 0.0687565 | 1.10439 | 3.88971 | 0.579704 | 0.000939103 | 5.3636e-05 | 4.92769e-06 | 1(Win) | true |
| simdjson (ondemand) | 4900.58 | 0.137104 | 753.594ms | 2158 | 320 | 106.086 | 419.956 | 0.0208398 | 1.15124 | 4.26552 | 0.57646 | 0.00046484 | 1.73772e-05 | 0 | 2(Loss) | true |
