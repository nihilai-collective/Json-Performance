
----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5117.85 | 0.0930232 | 799.688ms | 4669 | 320 | 209.607 | 870.034 | 0.019033 | 1.05473 | 4.8535 | 0.706361 | 0.00107759 | 2.74416e-05 | 4.68516e-06 | 1(Win) | true |
| simdjson (ondemand) | 4515.31 | 0.246219 | 811.978ms | 4669 | 640 | 3773.1 | 986.136 | 0.196702 | 1.1849 | 5.35639 | 0.63504 | 0.00135836 | 2.54337e-05 | 3.34654e-07 | 2(Loss) | true |
