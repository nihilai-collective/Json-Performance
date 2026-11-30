
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3914.67 | 0.170606 | 7161.52ms | 1151920 | 160 | 3.66743e+07 | 280626 | 0.159078 | 0.632347 | 1(Win) | true |
| Jsonifier | 3592.1 | 0.0929559 | 7821.45ms | 1151920 | 640 | 5.1723e+07 | 305826 | 0.460198 | 0.689146 | 2(Loss) | true |
| simdjson (reflection) | 3152.9 | 0.26707 | 9090.58ms | 1151920 | 30 | 2.59774e+07 | 348427 | 0.15219 | 0.785139 | 3(Loss) | true |
| simdjson (ondemand) | 3107.43 | 0.0911879 | 8945.99ms | 1151920 | 320 | 3.32557e+07 | 353525 | 0.0241165 | 0.79664 | 4(Loss) | true |
| Glaze | 2483.3 | 0.126451 | 5594.25ms | 1151920 | 640 | 2.00268e+08 | 442378 | 0.0558796 | 0.996894 | 5(Loss) | true |
