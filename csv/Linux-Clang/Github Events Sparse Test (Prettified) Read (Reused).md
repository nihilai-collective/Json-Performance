
----
### Github Events Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9090.28 | 0.0484225 | 1425.76ms | 65103 | 640 | 7000.39 | 6830.05 | 0.112062 | 0.569868 | 2.57836 | 0.325822 | 0.000628523 | 5.3761e-06 | 2.30404e-06 | 1(Win) | true |
| simdjson (ondemand) | 7969.66 | 0.0217748 | 1514.26ms | 65103 | 4890 | 14071.5 | 7790.42 | 0.232183 | 0.645672 | 2.85314 | 0.322888 | 0.00076262 | 2.67627e-06 | 4.68033e-07 | 2(Loss) | true |
