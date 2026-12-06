
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4620.52 | 0.0539886 | 6999.95ms | 1151920 | 1280 | 2.109e+07 | 237756 | 0.163787 | 0.535777 | 1(Win) | true |
| Jsonifier | 4115.16 | 0.226286 | 7631.85ms | 1151920 | 80 | 2.91929e+07 | 266954 | 0.191921 | 0.601571 | 2(Loss) | true |
| simdjson (ondemand) | 2695.11 | 0.170365 | 5880.97ms | 1151920 | 30 | 1.44669e+07 | 407610 | 0.293388 | 0.918569 | 3(Loss) | true |
| Glaze | 2484.31 | 0.152153 | 6064.66ms | 1151920 | 320 | 1.44859e+08 | 442198 | 0.524321 | 0.996517 | 4(Loss) | true |
