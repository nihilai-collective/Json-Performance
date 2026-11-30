
----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 713.053 | 0.0596319 | 1407.1ms | 5092 | 1280 | 21110.7 | 6810.31 | 0.162057 | 7.20509 | 31.3751 | 6.4185 | 0.00587901 | 9.8807e-05 | 4.35733e-05 | 1(Win) | true |
| simdjson (ondemand) | 444.371 | 0.0634949 | 1822.28ms | 5092 | 1280 | 61627.3 | 10928.1 | 0.29752 | 11.5398 | 55.9613 | 10.9183 | 0.0127409 | 0.000112002 | 6.44393e-05 | 2(Loss) | true |
