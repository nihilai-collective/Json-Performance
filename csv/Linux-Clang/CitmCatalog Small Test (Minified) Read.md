
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1799.76 | 0.118349 | 169.693ms | 3223 | 30 | 122.557 | 1707.83 | 0.212294 | 1.35364 | 1(Win) | true |
| Jsonifier (two-stage) | 1491.11 | 0.166531 | 212.5ms | 3223 | 4890 | 57623.6 | 2061.35 | 0.442444 | 1.63755 | 2(Loss) | true |
| Glaze | 1314.76 | 0.107492 | 282.604ms | 3223 | 30 | 189.454 | 2337.83 | 0.0142562 | 1.86213 | 3(Loss) | true |
| simdjson (ondemand) | 1043 | 0.168347 | 297.9ms | 3223 | 4890 | 120359 | 2946.98 | 0.0846532 | 2.35193 | 4(Loss) | true |
