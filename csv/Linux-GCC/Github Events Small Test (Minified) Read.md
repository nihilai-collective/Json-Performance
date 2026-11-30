
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1367.5 | 0.096189 | 837.503ms | 1691 | 160 | 205.874 | 1179.28 | 0.173534 | 3.89623 | 13.7901 | 2.63927 | 0.000591366 | 2.95683e-05 | 7.39208e-06 | 1(Win) | true |
| simdjson (ondemand) | 1244.23 | 0.103067 | 848.634ms | 1691 | 320 | 571.056 | 1296.12 | 0.0277348 | 4.26652 | 14.9627 | 2.81727 | 0.00152462 | 0.000127513 | 4.98965e-05 | 2(Loss) | true |
