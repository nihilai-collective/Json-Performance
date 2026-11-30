
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2807.57 | 0.137155 | 134.035ms | 3808 | 40 | 125.897 | 1293.5 | 0.219525 | 0.862487 | 1(Win) | true |
| Jsonifier (two-stage) | 2452.65 | 0.479564 | 151.606ms | 3808 | 2560 | 129079 | 1480.68 | 0.0078623 | 0.990007 | 2(Loss) | true |
| Glaze | 2147.2 | 0.0661195 | 175.767ms | 3808 | 160 | 200.09 | 1691.31 | 0.0103481 | 1.134 | 3(Loss) | true |
| simdjson (ondemand) | 1277.93 | 0.1096 | 289.189ms | 3808 | 40 | 388.025 | 2841.78 | 0.0419163 | 1.91926 | 4(Loss) | true |
