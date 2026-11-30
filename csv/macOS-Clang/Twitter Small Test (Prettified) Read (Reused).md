
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3039.75 | 0.306723 | 152.113ms | 3808 | 30 | 402.838 | 1194.7 | 0.0307005 | 1(Win) | true |
| Jsonifier (two-stage) | 2740.93 | 0.0876907 | 150.902ms | 3808 | 320 | 431.972 | 1324.95 | 0.067881 | 2(Loss) | true |
| Glaze | 2378.52 | 0.100147 | 170.177ms | 3808 | 320 | 748.185 | 1526.83 | 0.0478704 | 3(Loss) | true |
| simdjson (ondemand) | 1030.24 | 1.24135 | 373.869ms | 3808 | 80 | 153178 | 3524.99 | 0.148803 | 4(Loss) | true |
