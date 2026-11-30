
----
### Twitter Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5849.71 | 0.0290902 | 758.251ms | 2821 | 4890 | 87.5268 | 459.906 | 0.268846 | 0.955535 | 3.63524 | 0.507976 | 0.000721872 | 3.0374e-05 | 6.59674e-06 | 1(Win) | true |
| simdjson (ondemand) | 5573.97 | 0.167259 | 760.966ms | 2821 | 2560 | 1668.38 | 482.657 | 0.0937126 | 0.996295 | 4.00567 | 0.451968 | 0.000470938 | 2.50631e-05 | 5.53882e-06 | 2(Loss) | true |
