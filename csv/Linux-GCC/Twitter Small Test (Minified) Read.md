
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2436.62 | 0.18139 | 115.735ms | 2889 | 30 | 126.202 | 1130.73 | 0.0559795 | 0.992316 | 1(Win) | true |
| Jsonifier (two-stage) | 2055.97 | 0.0693354 | 137.216ms | 2889 | 320 | 276.263 | 1340.08 | 0.000466387 | 1.17985 | 2(Loss) | true |
| Glaze | 2019.84 | 0.127167 | 137.372ms | 2889 | 40 | 120.356 | 1364.05 | 0.0476749 | 1.20233 | 3(Loss) | true |
| simdjson (reflection) | 1995.66 | 0.22492 | 142.175ms | 2889 | 40 | 385.687 | 1380.58 | 0.0585848 | 1.21761 | 4(Loss) | true |
| simdjson (ondemand) | 1126.1 | 0.117115 | 248.698ms | 2889 | 30 | 246.309 | 2446.63 | 0.0857586 | 2.17396 | 5(Loss) | true |
