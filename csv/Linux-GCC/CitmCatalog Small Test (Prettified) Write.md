
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14158.1 | 0.143689 | 49.4322ms | 6938 | 80 | 36.0745 | 467.337 | 0.088344 | 0.164873 | 1(Win) | true |
| Glaze | 3930.64 | 0.268307 | 175.524ms | 6960 | 80 | 1642.27 | 1688.67 | 0.3467 | 0.620415 | 2(Loss) | true |
| simdjson (reflection) | 551.191 | 0.0980797 | 1212.19ms | 6938 | 2560 | 354865 | 12004.2 | 0.138263 | 4.4816 | 3(Loss) | true |
