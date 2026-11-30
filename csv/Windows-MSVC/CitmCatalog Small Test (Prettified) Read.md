
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1016.77 | 0.272428 | 570.908ms | 5839 | 30 | 6678.16 | 5476.67 | 0.18226 | 2.40972 | 1(Win) | true |
| Jsonifier | 1003.56 | 0.146895 | 586.933ms | 5839 | 80 | 5314.87 | 5548.75 | 0.0675371 | 2.44003 | 2(Loss) | true |
| Glaze | 698.464 | 0.179576 | 833.496ms | 5839 | 40 | 8198.72 | 7972.5 | 0.385256 | 3.5224 | 3(Loss) | true |
| simdjson (ondemand) | 685.882 | 0.279061 | 836.712ms | 5839 | 2560 | 1.31406e+06 | 8118.75 | 0.343749 | 3.59441 | 4(Loss) | true |
