
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2730.67 | 0.539835 | 5914.29ms | 1151920 | 80 | 3.77326e+08 | 402302 | 0.217026 | 0.906599 | 1(Win) | true |
| Jsonifier (two-stage) | 2646.64 | 0.434716 | 6058.42ms | 1151920 | 30 | 9.76763e+07 | 415077 | 0.298019 | 0.935363 | 2(Loss) | true |
| Glaze | 1298.93 | 0.262686 | 5757.33ms | 1151920 | 30 | 1.48069e+08 | 845737 | 0.245728 | 1.90597 | 3(Loss) | true |
| simdjson (ondemand) | 1082.21 | 0.297484 | 6657.53ms | 1151920 | 30 | 2.7357e+08 | 1.0151e+06 | 0.698702 | 2.28765 | 4(Loss) | true |
