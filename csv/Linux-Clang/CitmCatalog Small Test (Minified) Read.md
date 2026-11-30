
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1171.74 | 0.0875587 | 1138.27ms | 5092 | 80 | 1053.42 | 4144.35 | 0.010256 | 4.43953 | 18.2773 | 3.33032 | 0.00239101 | 0.000201296 | 7.60998e-05 | 1(Win) | true |
| simdjson (ondemand) | 1115.91 | 0.0895162 | 1163.29ms | 5092 | 320 | 4855.93 | 4351.71 | 0.147141 | 4.6568 | 18.5786 | 3.12019 | 0.00228729 | 4.11184e-05 | 1.10467e-05 | 2(Loss) | true |
