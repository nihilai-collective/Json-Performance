
----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7510.52 | 0.0547818 | 769.537ms | 4630 | 1280 | 132.771 | 587.91 | 0.0197961 | 0.731238 | 3.65594 | 0.505184 | 0.000453395 | 1.67049e-05 | 5.39957e-06 | 1(Win) | true |
| simdjson (ondemand) | 6090.01 | 0.224268 | 786.048ms | 4630 | 1280 | 3384.3 | 725.041 | 0.101714 | 0.888996 | 4.10497 | 0.492441 | 0.000440571 | 7.42441e-06 | 3.37473e-07 | 2(Loss) | true |
