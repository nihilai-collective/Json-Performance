
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2370.17 | 0.070977 | 5343.69ms | 500299 | 1280 | 2.61303e+07 | 201303 | 0.1025 | 2.10998 | 9.35187 | 1.86369 | 0.0100088 | 0.00702741 | 6.59403e-05 | 1(Win) | true |
| Glaze | 1767.45 | 0.130407 | 7083.36ms | 500299 | 320 | 3.96568e+07 | 269949 | 0.147192 | 2.80799 | 12.526 | 2.36326 | 0.0139048 | 0.00390149 | 5.03886e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1722.23 | 0.0635981 | 7289.88ms | 500299 | 1280 | 3.97349e+07 | 277037 | 0.0739299 | 2.89871 | 13.0154 | 2.33423 | 0.0142787 | 0.0395588 | 9.49011e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1086.51 | 0.163426 | 5671.75ms | 500299 | 640 | 3.29619e+08 | 439133 | 0.236328 | 4.59254 | 19.1917 | 2.85338 | 0.0175763 | 0.0326237 | 0.000332595 | 4(Loss) | true |
