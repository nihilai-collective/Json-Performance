
----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 694.503 | 0.0549002 | 8842.85ms | 500299 | 320 | 4.55208e+07 | 686998 | 0.0305184 | 7.31052 | 35.7185 | 7.43625 | 0.0225555 | 0.0120627 | 0.000225952 | 1(Win) | true |
| simdjson (ondemand) | 416.293 | 0.0346269 | 7282.28ms | 500299 | 320 | 5.04009e+07 | 1.14612e+06 | 0.0887643 | 12.1318 | 65.5943 | 13.0814 | 0.033535 | 0.0260786 | 0.000127786 | 2(Loss) | true |
