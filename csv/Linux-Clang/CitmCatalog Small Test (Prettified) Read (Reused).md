
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2782.72 | 0.166471 | 961.777ms | 5839 | 40 | 443.887 | 2001.1 | 0.0815552 | 1.81999 | 7.51858 | 1.45265 | 0.000787806 | 2.99709e-05 | 4.28156e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2643.82 | 0.221018 | 975.781ms | 5839 | 30 | 650.116 | 2106.23 | 0.0696831 | 1.95073 | 8.19592 | 1.28018 | 0.000622253 | 6.27961e-05 | 1.14175e-05 | 2(Loss) | true |
| Glaze | 1985.43 | 0.171994 | 1040.82ms | 5839 | 2560 | 59570.8 | 2804.68 | 0.19148 | 2.57427 | 10.3523 | 1.94622 | 0.00152959 | 2.7228e-05 | 2.67597e-06 | 3(Loss) | true |
| simdjson (ondemand) | 1893.9 | 0.247453 | 1059.04ms | 5839 | 1280 | 67757.8 | 2940.23 | 0.174823 | 2.69548 | 10.4275 | 1.52869 | 0.000925217 | 4.56253e-05 | 1.4584e-05 | 4(Loss) | true |
