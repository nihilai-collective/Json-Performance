
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2474.18 | 0.0829052 | 144.9ms | 3223 | 160 | 169.723 | 1242.31 | 0.0951757 | 0.980042 | 1(Win) | true |
| Jsonifier (two-stage) | 2050.46 | 0.0743346 | 171.26ms | 3223 | 40 | 49.666 | 1499.03 | 0.0105635 | 1.18641 | 2(Loss) | true |
| Glaze | 1608.06 | 0.298559 | 208.505ms | 3223 | 1280 | 41685.7 | 1911.43 | 0.0538991 | 1.51901 | 3(Loss) | true |
| simdjson (ondemand) | 1517.39 | 0.0949514 | 223.899ms | 3223 | 80 | 295.952 | 2025.65 | 0.0172754 | 1.61003 | 4(Loss) | true |
| simdjson (reflection) | 1493.24 | 0.229925 | 233.904ms | 3223 | 30 | 671.972 | 2058.4 | 0.324439 | 1.6362 | 5(Loss) | true |
