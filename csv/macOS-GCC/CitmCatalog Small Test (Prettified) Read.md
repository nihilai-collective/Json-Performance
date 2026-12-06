
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1897.75 | 0.189303 | 297.433ms | 5839 | 4890 | 150877 | 2934.26 | 0.089803 | 1(Win) | true |
| Jsonifier (two-stage) | 1759.07 | 0.267834 | 319.932ms | 5839 | 2560 | 184028 | 3165.6 | 0.327456 | 2(Loss) | true |
| simdjson (reflection) | 1498.28 | 0.408483 | 373.773ms | 5839 | 1280 | 295019 | 3716.6 | 0.102349 | 3(Loss) | true |
| simdjson (ondemand) | 1451.34 | 0.580223 | 425.583ms | 5839 | 320 | 158591 | 3836.8 | 0.292765 | 4(Loss) | true |
| Glaze | 1384.65 | 0.268765 | 407.723ms | 5839 | 320 | 37384.7 | 4021.6 | 0.179354 | 5(Loss) | true |
