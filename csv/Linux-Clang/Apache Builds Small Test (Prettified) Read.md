
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3002.88 | 0.403458 | 118.718ms | 3370 | 30 | 559.375 | 1070.27 | 0.218491 | 0.802888 | 1(Win) | true |
| Jsonifier (two-stage) | 2534.95 | 0.236535 | 130.366ms | 3370 | 4890 | 43976.4 | 1267.83 | 0.589173 | 0.95372 | 2(Loss) | true |
| Glaze | 2107.36 | 0.0938354 | 157.352ms | 3370 | 40 | 81.9173 | 1525.08 | 0.0125661 | 1.15264 | 3(Loss) | true |
| simdjson (ondemand) | 1762.21 | 0.210011 | 188.492ms | 3370 | 40 | 586.794 | 1823.78 | 0.0379106 | 1.38448 | 4(Loss) | true |
