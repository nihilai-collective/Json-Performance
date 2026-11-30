
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1266.68 | 0.0328086 | 9803.61ms | 500299 | 1280 | 1.95486e+07 | 376673 | 0.0317033 | 3.9753 | 17.7787 | 3.19847 | 0.0168871 | 0.0128496 | 8.51834e-05 | 1(Win) | true |
| simdjson (ondemand) | 1125.24 | 0.057978 | 5492.23ms | 500299 | 320 | 1.93395e+07 | 424018 | 0.0869631 | 4.48329 | 18.651 | 3.00358 | 0.0202783 | 0.0246118 | 7.07265e-05 | 2(Loss) | true |
