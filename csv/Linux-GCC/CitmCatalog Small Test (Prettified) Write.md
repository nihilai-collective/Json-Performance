
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13314.7 | 0.0783096 | 52.5178ms | 6938 | 320 | 48.46 | 496.938 | 0.085597 | 0.175622 | 1(Win) | true |
| Glaze | 3901.74 | 0.0722027 | 174.035ms | 6960 | 160 | 241.395 | 1701.18 | 0.037827 | 0.624328 | 2(Loss) | true |
| simdjson (reflection) | 523.531 | 0.169628 | 1255.21ms | 6938 | 2560 | 1.17657e+06 | 12638.4 | 0.048818 | 4.71822 | 3(Loss) | true |
