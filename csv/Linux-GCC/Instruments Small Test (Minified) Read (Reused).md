
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2981.14 | 0.0440197 | 155.849ms | 4669 | 160 | 69.1667 | 1493.62 | 0.0978204 | 0.815193 | 1(Win) | true |
| Jsonifier (two-stage) | 2372.02 | 0.0442626 | 194.515ms | 4669 | 160 | 110.46 | 1877.17 | 0.200033 | 1.02844 | 2(Loss) | true |
| Glaze | 1756.68 | 0.345443 | 260.054ms | 4669 | 1280 | 98135.2 | 2534.72 | 0.0189591 | 1.39437 | 3(Loss) | true |
| simdjson (reflection) | 1619.36 | 0.11632 | 279.732ms | 4669 | 40 | 409.199 | 2749.68 | 0.0573123 | 1.51341 | 4(Loss) | true |
| simdjson (ondemand) | 1180.36 | 0.258115 | 390.933ms | 4669 | 1280 | 121355 | 3772.34 | 0.556326 | 2.08302 | 5(Loss) | true |
