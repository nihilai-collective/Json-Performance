
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1906.68 | 0.353289 | 1292.26ms | 25388 | 640 | 1.28807e+06 | 12698.4 | 0.494621 | 1.29524 | 1(Win) | true |
| Jsonifier (two-stage) | 1815.44 | 0.121827 | 1350.13ms | 25388 | 30 | 7919.54 | 13336.7 | 0.373506 | 1.36199 | 2(Loss) | true |
| Glaze | 1283.23 | 0.19721 | 1930.55ms | 25388 | 2560 | 3.54442e+06 | 18867.9 | 0.043044 | 1.92584 | 3(Loss) | true |
| simdjson (ondemand) | 1158.17 | 0.119398 | 2140.79ms | 25388 | 4890 | 3.0466e+06 | 20905.2 | 0.178394 | 2.13435 | 4(Loss) | true |
