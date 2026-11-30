
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2501.78 | 0.058458 | 293.703ms | 5839 | 320 | 541.773 | 2225.82 | 0.107379 | 1(Win) | true |
| Jsonifier (two-stage) | 2237.43 | 0.195521 | 302.807ms | 5839 | 30 | 710.372 | 2488.8 | 0.0562837 | 2(Loss) | true |
| Glaze | 1621.92 | 0.172597 | 398.849ms | 5839 | 40 | 1404.56 | 3433.28 | 0.038122 | 3(Loss) | true |
| simdjson (ondemand) | 1497.31 | 0.10708 | 415.402ms | 5839 | 160 | 2537.43 | 3719.01 | 0.00789799 | 4(Loss) | true |
