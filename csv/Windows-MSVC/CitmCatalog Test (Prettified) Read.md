
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2330.07 | 0.694658 | 5969.38ms | 1151920 | 30 | 3.21789e+08 | 471470 | 0.851355 | 1.06244 | 1(Win) | true |
| Jsonifier | 2258.61 | 0.192928 | 6083.56ms | 1151920 | 160 | 1.40888e+08 | 486387 | 0.268482 | 1.09606 | 2(Loss) | true |
| Glaze | 1195.6 | 0.21389 | 5888.96ms | 1151920 | 320 | 1.23596e+09 | 918832 | 0.346418 | 2.07068 | 3(Loss) | true |
| simdjson (ondemand) | 1166.56 | 0.186616 | 6049.87ms | 1151920 | 80 | 2.47066e+08 | 941702 | 1.1393 | 2.12222 | 4(Loss) | true |
