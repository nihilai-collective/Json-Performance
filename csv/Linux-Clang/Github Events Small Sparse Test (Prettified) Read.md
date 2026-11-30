
----
### Github Events Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5457.2 | 0.118319 | 752.459ms | 2158 | 320 | 63.7124 | 377.122 | 0.0902408 | 1.03407 | 3.8531 | 0.57924 | 0.000463392 | 8.6886e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5071.72 | 0.043018 | 754.848ms | 2158 | 4890 | 149.006 | 405.785 | 0.123371 | 1.11263 | 4.25116 | 0.571826 | 0.000463961 | 1.91422e-05 | 5.87532e-06 | 2(Loss) | true |
