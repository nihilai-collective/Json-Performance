
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 847.727 | 0.144814 | 671.042ms | 5839 | 80 | 7238.92 | 6568.75 | 0.0190331 | 2.8935 | 1(Win) | true |
| Jsonifier | 835.563 | 0.119256 | 690.217ms | 5839 | 160 | 10106.5 | 6664.38 | 0.404896 | 2.93663 | 2(Loss) | true |
| Glaze | 696.644 | 0.198337 | 807.143ms | 5839 | 30 | 7540.23 | 7993.33 | 0.0834725 | 3.52678 | 3(Loss) | true |
| simdjson (ondemand) | 691.525 | 0.169652 | 826.038ms | 5839 | 80 | 14930.4 | 8052.5 | 0.530587 | 3.55813 | 4(Loss) | true |
