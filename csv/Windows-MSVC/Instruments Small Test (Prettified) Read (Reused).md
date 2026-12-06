
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1838.84 | 0.0761651 | 435.27ms | 7932 | 160 | 1570.75 | 4113.75 | 0.0608088 | 1.33775 | 1(Win) | true |
| Jsonifier (two-stage) | 1798.94 | 0.189448 | 454.267ms | 7932 | 40 | 2538.46 | 4205 | 0.19857 | 1.36334 | 2(Loss) | true |
| simdjson (ondemand) | 1365.92 | 0.297641 | 577.896ms | 7932 | 2560 | 695566 | 5538.05 | 0.284151 | 1.80044 | 3(Loss) | true |
| Glaze | 1276.72 | 0.492245 | 623.053ms | 7932 | 160 | 136101 | 5925 | 0.381194 | 1.92845 | 4(Loss) | true |
