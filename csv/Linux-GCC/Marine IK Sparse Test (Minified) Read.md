
----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4469.99 | 0.0881 | 5082.25ms | 1834197 | 320 | 3.80348e+07 | 391327 | 0.00635858 | 1.14717 | 5.7703 | 0.914996 | 0.00627536 | 0.0755437 | 2.34946e-06 | 1(Win) | true |
| simdjson (ondemand) | 4295.11 | 0.0680194 | 5266.34ms | 1834197 | 320 | 2.45561e+07 | 407260 | 0.133347 | 1.17651 | 6.53624 | 0.877311 | 0.00387343 | 0.0754613 | 1.78041e-06 | 2(Loss) | true |
