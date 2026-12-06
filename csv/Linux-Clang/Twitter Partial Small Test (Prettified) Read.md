
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8407.25 | 0.0688103 | 46.7475ms | 3808 | 320 | 28.2711 | 431.959 | 0.0122971 | 0.275263 | 1(Win) | true |
| Jsonifier | 8295.36 | 0.0775484 | 46.5686ms | 3808 | 640 | 73.7647 | 437.786 | 0.282397 | 0.280181 | 2(Loss) | true |
| simdjson (ondemand) | 7775.44 | 0.0578483 | 49.6397ms | 3808 | 320 | 23.3601 | 467.059 | 0.160166 | 0.301215 | 3(Loss) | true |
| Glaze | 3760.09 | 0.0754215 | 100.608ms | 3808 | 80 | 42.45 | 965.825 | 0.119211 | 0.64007 | 4(Loss) | true |
