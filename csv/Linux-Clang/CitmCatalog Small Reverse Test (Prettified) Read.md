
----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1175.87 | 0.10568 | 1192.82ms | 5839 | 640 | 16029.6 | 4735.63 | 0.0937923 | 4.39776 | 17.471 | 3.53297 | 0.00255047 | 4.81675e-05 | 2.40837e-05 | 1(Win) | true |
| simdjson (ondemand) | 781.049 | 0.0284253 | 1438.88ms | 5839 | 4890 | 20083.5 | 7129.52 | 0.290048 | 6.59444 | 30.2692 | 5.76417 | 0.00718699 | 5.22192e-05 | 1.43244e-05 | 2(Loss) | true |
