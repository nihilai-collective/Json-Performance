
----
### Apache Builds Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1595.55 | 0.104511 | 166.81ms | 2632 | 160 | 432.506 | 1573.17 | 0.279305 | 1(Win) | true |
| Jsonifier (two-stage) | 1438.41 | 0.115413 | 179.601ms | 2632 | 2560 | 10383.9 | 1745.03 | 0.148723 | 2(Loss) | true |
| Glaze | 1193.95 | 0.117301 | 212.111ms | 2632 | 2560 | 15568.5 | 2102.32 | 0.0224133 | 3(Loss) | true |
| simdjson (ondemand) | 963.506 | 0.108293 | 265.237ms | 2632 | 2560 | 20375.3 | 2605.14 | 0.00520278 | 4(Loss) | true |
