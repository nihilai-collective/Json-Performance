
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3176.45 | 0.0963998 | 87.1535ms | 2632 | 80 | 46.4226 | 790.212 | 0.0237222 | 0.753923 | 1(Win) | true |
| Jsonifier (two-stage) | 2818.27 | 0.175581 | 98.952ms | 2632 | 160 | 391.275 | 890.644 | 1.11238 | 0.852049 | 2(Loss) | true |
| Glaze | 2411.29 | 0.104979 | 112.251ms | 2632 | 30 | 35.8264 | 1040.97 | 0.00640471 | 1.00128 | 3(Loss) | true |
| simdjson (ondemand) | 1745.04 | 0.159271 | 159.322ms | 2632 | 40 | 209.938 | 1438.4 | 0.00463456 | 1.39063 | 4(Loss) | true |
