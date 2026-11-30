
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 25578.9 | 0.682237 | 5627.22ms | 1439562 | 40 | 5.36322e+06 | 53672 | 0.0903832 | 0.0967272 | 1(Win) | true |
| Glaze | 5192.28 | 0.107702 | 6788.12ms | 1439584 | 640 | 5.19023e+07 | 264411 | 0.558514 | 0.476742 | 2(Loss) | true |
| simdjson (reflection) | 580.351 | 0.19073 | 7353.27ms | 1439562 | 40 | 8.14284e+08 | 2.36559e+06 | 0.225101 | 4.26593 | 3(Loss) | true |
