
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2697.6 | 0.0661897 | 5184.49ms | 1151920 | 160 | 1.16249e+07 | 407235 | 0.0116654 | 1.12656 | 1(Win) | true |
| Jsonifier | 2659.7 | 0.121978 | 5244.38ms | 1151920 | 40 | 1.01532e+07 | 413038 | 0.0680385 | 1.14263 | 2(Loss) | true |
| Glaze | 1670.13 | 0.0839398 | 8350.75ms | 1151920 | 640 | 1.95102e+08 | 657768 | 0.107081 | 1.81975 | 3(Loss) | true |
| simdjson (ondemand) | 1366.28 | 0.102986 | 5065.06ms | 1151920 | 320 | 2.19418e+08 | 804047 | 0.0630008 | 2.22439 | 4(Loss) | true |
