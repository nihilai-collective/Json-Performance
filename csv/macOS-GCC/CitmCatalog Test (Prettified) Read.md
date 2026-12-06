
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3020.54 | 0.257026 | 9264.75ms | 1151920 | 640 | 5.59257e+08 | 363696 | 0.433858 | 1(Win) | true |
| Jsonifier (two-stage) | 2996.54 | 0.0641895 | 9542.31ms | 1151920 | 640 | 3.54416e+07 | 366608 | 0.209593 | 2(Loss) | true |
| simdjson (reflection) | 2260.34 | 0.129556 | 6294.62ms | 1151920 | 80 | 3.17178e+07 | 486013 | 0.0494058 | 3(Loss) | true |
| simdjson (ondemand) | 2016.67 | 0.631837 | 6879.21ms | 1151920 | 80 | 9.47714e+08 | 544739 | 0.872848 | 4(Loss) | true |
| Glaze | 1674.72 | 1.26217 | 8060.87ms | 1151920 | 30 | 2.05645e+09 | 655966 | 0.066389 | 5(Loss) | true |
