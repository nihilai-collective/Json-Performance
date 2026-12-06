
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2571.51 | 0.0427586 | 9572.83ms | 500299 | 2560 | 1.61128e+07 | 185542 | 0.228603 | 0.9626 | 1(Win) | true |
| Jsonifier (two-stage) | 2141.96 | 0.228132 | 5863.4ms | 500299 | 40 | 1.03293e+07 | 222750 | 0.155565 | 1.15568 | 2(Loss) | true |
| Glaze | 1636.3 | 0.163582 | 7440.89ms | 500299 | 1280 | 2.91213e+08 | 291586 | 0.22282 | 1.51286 | 3(Loss) | true |
| simdjson (ondemand) | 1601.78 | 0.213863 | 7697.94ms | 500299 | 30 | 1.21744e+07 | 297871 | 0.0322407 | 1.54549 | 4(Loss) | true |
| simdjson (reflection) | 1557.38 | 0.206167 | 7832.17ms | 500299 | 30 | 1.19683e+07 | 306363 | 0.223874 | 1.5895 | 5(Loss) | true |
