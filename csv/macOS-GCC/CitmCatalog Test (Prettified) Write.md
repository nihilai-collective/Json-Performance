
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 19058.8 | 0.155804 | 7337.23ms | 1439562 | 320 | 4.03067e+06 | 72033.6 | 0.00444217 | 1(Win) | true |
| Glaze | 3946.51 | 0.0764582 | 9011.1ms | 1439584 | 1280 | 9.05535e+07 | 347875 | 0.106128 | 2(Loss) | true |
| simdjson (reflection) | 360.087 | 0.0837573 | 5732.19ms | 1439562 | 80 | 8.15795e+08 | 3.81261e+06 | 0.117979 | 3(Loss) | true |
