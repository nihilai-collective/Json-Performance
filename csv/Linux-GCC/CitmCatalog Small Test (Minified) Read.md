
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2018.37 | 0.0311553 | 155.989ms | 3223 | 320 | 72.0335 | 1522.86 | 0.148553 | 1.20564 | 1(Win) | true |
| Jsonifier (two-stage) | 1665.98 | 0.100609 | 187.873ms | 3223 | 40 | 137.82 | 1844.97 | 0.0230302 | 1.46316 | 2(Loss) | true |
| Glaze | 1403.5 | 0.0867984 | 224.39ms | 3223 | 40 | 144.538 | 2190.03 | 0.0414587 | 1.74305 | 3(Loss) | true |
| simdjson (ondemand) | 1306.32 | 0.0622179 | 235.34ms | 3223 | 80 | 171.452 | 2352.94 | 0.218822 | 1.87305 | 4(Loss) | true |
| simdjson (reflection) | 1258.75 | 0.108593 | 254.944ms | 3223 | 160 | 1125.04 | 2441.86 | 0.359087 | 1.94519 | 5(Loss) | true |
