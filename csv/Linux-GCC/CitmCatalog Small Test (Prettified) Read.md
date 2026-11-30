
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2314.41 | 0.0539464 | 1124.36ms | 9739 | 640 | 2999.53 | 4013.05 | 0.0227332 | 2.24875 | 9.38885 | 1.67492 | 0.000622658 | 4.26764e-05 | 2.55095e-05 | 1(Win) | true |
| simdjson (ondemand) | 2031.31 | 0.0421056 | 1184.56ms | 9739 | 2560 | 9488.42 | 4572.33 | 0.167514 | 2.54862 | 10.0194 | 1.68518 | 0.0021329 | 5.85998e-05 | 3.46144e-05 | 2(Loss) | true |
