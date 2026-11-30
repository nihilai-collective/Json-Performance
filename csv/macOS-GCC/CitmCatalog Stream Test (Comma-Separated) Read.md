
----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (generic) | 972.985 | 0.0817238 | 7150.85ms | 4525119 | 30 | 3.94155e+08 | 4.43531e+06 | 0.0198128 | 1(Win) | true |
| simdjson (ondemand) | 726.197 | 0.517079 | 9508.12ms | 4525119 | 40 | 3.7768e+10 | 5.94259e+06 | 1.20645 | 2(Loss) | true |
