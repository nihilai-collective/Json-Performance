
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1924.46 | 0.113362 | 212.924ms | 3223 | 4890 | 16030.4 | 1597.17 | 0.101626 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.05 | 0.114781 | 269.464ms | 3223 | 2560 | 15408.2 | 2137.4 | 0.112488 | 2(Loss) | true |
| Glaze | 1175.38 | 0.0992985 | 311.277ms | 3223 | 4890 | 32973 | 2615.06 | 0.0938322 | 3(Loss) | true |
| simdjson (ondemand) | 894.028 | 0.0840968 | 392.757ms | 3223 | 320 | 2675.02 | 3438.03 | 0.0170003 | 4(Loss) | true |
