
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1446.52 | 0.150129 | 9501.68ms | 500299 | 30 | 7.35637e+06 | 329842 | 0.153926 | 3.49289 | 16.6415 | 2.92211 | 0.0106124 | 0.0102149 | 0.000135586 | 1(Win) | true |
| simdjson (ondemand) | 1258.54 | 0.115696 | 5351.24ms | 500299 | 640 | 1.23123e+08 | 379107 | 0.102701 | 3.99841 | 17.5064 | 2.72713 | 0.0145072 | 0.0183082 | 8.59455e-05 | 2(Loss) | true |
