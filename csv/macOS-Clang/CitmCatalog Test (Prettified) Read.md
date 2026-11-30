
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2869.51 | 0.389884 | 9760.76ms | 1151920 | 640 | 1.42588e+09 | 382838 | 0.793329 | 1(Win) | true |
| Jsonifier (two-stage) | 2408.14 | 1.25994 | 5955.9ms | 1151920 | 30 | 9.91064e+08 | 456185 | 0.134439 | 2(Loss) | true |
| Glaze | 1730 | 0.397938 | 7990.68ms | 1151920 | 320 | 2.0433e+09 | 635003 | 1.33278 | 3(Loss) | true |
| simdjson (ondemand) | 1496.22 | 0.74602 | 9688ms | 1151920 | 160 | 4.80035e+09 | 734220 | 0.883112 | 4(Loss) | true |
