
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16240.7 | 0.858721 | 7740ms | 1439562 | 640 | 3.37236e+08 | 84532.8 | 0.239057 | 1(Win) | true |
| Glaze | 3421.14 | 0.792813 | 5305.51ms | 1439584 | 30 | 3.03665e+08 | 401297 | 0.719625 | 2(Loss) | true |
| simdjson (reflection) | 314.684 | 0.9877 | 6819.53ms | 1439562 | 30 | 5.57035e+10 | 4.3627e+06 | 2.63259 | 3(Loss) | true |
