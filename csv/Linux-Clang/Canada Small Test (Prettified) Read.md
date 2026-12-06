
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1910.61 | 0.277306 | 585.456ms | 11579 | 640 | 164398 | 5779.63 | 0.0774601 | 1.28768 | 1(Win) | true |
| Jsonifier | 1893.78 | 0.120511 | 588.275ms | 11579 | 4890 | 241461 | 5830.98 | 0.385646 | 1.3016 | 2(Loss) | true |
| simdjson (ondemand) | 1750.48 | 0.0505982 | 639.584ms | 11579 | 80 | 815.058 | 6308.32 | 0.249837 | 1.40842 | 3(Loss) | true |
| Glaze | 1553.48 | 0.402973 | 696.136ms | 11579 | 320 | 262564 | 7108.31 | 0.267081 | 1.5876 | 4(Loss) | true |
