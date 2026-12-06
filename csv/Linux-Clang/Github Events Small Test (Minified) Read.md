
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1308.17 | 0.125174 | 838.561ms | 1691 | 160 | 380.987 | 1232.76 | 0.00507017 | 4.06269 | 13.848 | 2.644 | 0.000595062 | 0.000103489 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1133.1 | 0.200967 | 856.932ms | 1691 | 30 | 245.426 | 1423.23 | 0.211233 | 4.68043 | 16.8078 | 2.9113 | 0.00216834 | 0.000256259 | 9.8561e-05 | 2(Loss) | true |
