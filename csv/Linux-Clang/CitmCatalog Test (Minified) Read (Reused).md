
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2945.21 | 0.146984 | 5098.54ms | 500299 | 320 | 1.81434e+07 | 161999 | 0.0569713 | 1.68967 | 8.19884 | 1.58368 | 0.00654148 | 0.00361134 | 2.49101e-05 | 1(Win) | true |
| Glaze | 2101.5 | 0.0697405 | 6894.95ms | 500299 | 1280 | 3.2091e+07 | 227039 | 0.0270807 | 2.3642 | 11.3891 | 2.0883 | 0.00947571 | 0.00239994 | 2.64982e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2036.8 | 0.076464 | 7050.82ms | 500299 | 1280 | 4.10665e+07 | 234251 | 0.00889557 | 2.44848 | 11.8657 | 2.05517 | 0.0101488 | 0.0285475 | 4.23528e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1246.02 | 0.325792 | 5360.47ms | 500299 | 30 | 4.66883e+07 | 382916 | 0.0328553 | 3.96994 | 18.0265 | 2.5673 | 0.00939198 | 0.0214397 | 4.99035e-05 | 4(Loss) | true |
