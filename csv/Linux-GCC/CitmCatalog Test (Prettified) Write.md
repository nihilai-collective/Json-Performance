
----
### CitmCatalog Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 24205.3 | 0.297981 | 5578.04ms | 1439562 | 160 | 4.57023e+06 | 56717.8 | 0.348089 | 0.102225 | 1(Win) | true |
| Glaze | 5074.7 | 0.276755 | 6965.5ms | 1439584 | 80 | 4.48472e+07 | 270537 | 0.328549 | 0.487812 | 2(Loss) | true |
| simdjson (reflection) | 576.252 | 0.161462 | 7462.6ms | 1439562 | 40 | 5.91882e+08 | 2.38242e+06 | 1.22191 | 4.29627 | 3(Loss) | true |
