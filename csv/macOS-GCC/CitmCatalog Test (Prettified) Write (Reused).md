
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 19143.8 | 0.222893 | 7307.5ms | 1439562 | 160 | 4.08806e+06 | 71713.6 | 0.00223115 | 1(Win) | true |
| Glaze | 4576.96 | 0.0575029 | 7676.63ms | 1439584 | 640 | 1.90405e+07 | 299958 | 0.0232087 | 2(Loss) | true |
| simdjson (reflection) | 360.42 | 0.107738 | 5850.68ms | 1439562 | 40 | 6.73656e+08 | 3.80909e+06 | 0.0323261 | 3(Loss) | true |
