
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2456 | 0.117825 | 832.814ms | 2632 | 2560 | 3712.19 | 1022.02 | 0.0577471 | 2.14632 | 8.85904 | 1.48138 | 0.00208863 | 4.80861e-05 | 1.00921e-05 | 1(Win) | true |
| simdjson (ondemand) | 1839.6 | 0.0510832 | 865.959ms | 2632 | 4890 | 2375.7 | 1364.47 | 0.102477 | 2.85599 | 9.90093 | 1.75724 | 0.00209984 | 4.46759e-05 | 8.3136e-06 | 2(Loss) | true |
