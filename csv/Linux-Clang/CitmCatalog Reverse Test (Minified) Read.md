
----
### CitmCatalog Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 698.933 | 0.161774 | 8765.43ms | 500299 | 30 | 3.65869e+07 | 682644 | 0.118352 | 7.27054 | 35.3618 | 7.40905 | 0.0222052 | 0.00893706 | 1.57239e-05 | 1(Win) | true |
| simdjson (ondemand) | 417.354 | 0.0747844 | 7256.34ms | 500299 | 320 | 2.33896e+08 | 1.14321e+06 | 0.257514 | 12.1867 | 65.5648 | 13.0652 | 0.0316128 | 0.0166219 | 5.70784e-05 | 2(Loss) | true |
