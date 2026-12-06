
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2503.5 | 0.0559997 | 278.511ms | 5839 | 320 | 496.481 | 2224.29 | 0.229322 | 1(Win) | true |
| Jsonifier (two-stage) | 2236.47 | 0.137882 | 303.519ms | 5839 | 2560 | 30172.1 | 2489.86 | 0.0373372 | 2(Loss) | true |
| Glaze | 1622.23 | 0.0527867 | 394.02ms | 5839 | 640 | 2101.27 | 3432.63 | 0.236276 | 3(Loss) | true |
| simdjson (ondemand) | 1515.61 | 0.188006 | 414.797ms | 5839 | 1280 | 61074.1 | 3674.11 | 0.00176485 | 4(Loss) | true |
