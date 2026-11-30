
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2452.57 | 0.152669 | 233.038ms | 5839 | 40 | 480.615 | 2270.47 | 0.0326764 | 0.996652 | 1(Win) | true |
| Jsonifier | 2322.24 | 0.306809 | 242.879ms | 5839 | 80 | 4330.02 | 2397.9 | 0.371855 | 1.0532 | 2(Loss) | true |
| simdjson (ondemand) | 1739.29 | 0.123436 | 327.337ms | 5839 | 40 | 624.708 | 3201.6 | 0.100889 | 1.41108 | 3(Loss) | true |
| Glaze | 1714.76 | 0.165197 | 338.826ms | 5839 | 160 | 4604.64 | 3247.4 | 0.016549 | 1.43133 | 4(Loss) | true |
