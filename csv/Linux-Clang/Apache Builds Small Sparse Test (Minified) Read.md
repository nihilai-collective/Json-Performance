
----
### Apache Builds Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3116.98 | 0.0820221 | 794.354ms | 2632 | 640 | 279.221 | 805.291 | 0.105275 | 1.73292 | 6.7728 | 1.19301 | 0.000635805 | 2.01843e-05 | 1.18731e-06 | 1(Win) | true |
| simdjson (ondemand) | 2405.2 | 0.0629887 | 818.133ms | 2632 | 640 | 276.55 | 1043.6 | 0.14424 | 2.21415 | 8.2519 | 1.35524 | 0.00296353 | 2.79018e-05 | 7.12386e-06 | 2(Loss) | true |
