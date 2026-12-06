
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 27302.8 | 0.100614 | 5094.45ms | 1439562 | 1280 | 3.27619e+06 | 50283.2 | 0.011785 | 0.0906208 | 1(Win) | true |
| Glaze | 6460.16 | 0.0747676 | 5448.5ms | 1439584 | 320 | 8.07913e+06 | 212517 | 0.0265658 | 0.383185 | 2(Loss) | true |
| simdjson (reflection) | 606.948 | 0.21282 | 7031.57ms | 1439562 | 80 | 1.85383e+09 | 2.26193e+06 | 1.03527 | 4.07905 | 3(Loss) | true |
