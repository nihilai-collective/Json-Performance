
----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6022.05 | 0.052982 | 757.711ms | 2889 | 320 | 18.8024 | 457.512 | 0.0355308 | 0.915018 | 3.53825 | 0.488058 | 0.000347222 | 2.81239e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 5547.05 | 0.0688986 | 760.642ms | 2889 | 4890 | 572.667 | 496.691 | 0.312324 | 0.99726 | 3.85324 | 0.434407 | 0.000928704 | 2.94467e-05 | 4.03477e-06 | 2(Loss) | true |
