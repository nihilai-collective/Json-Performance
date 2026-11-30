
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1702.37 | 0.0626451 | 193.045ms | 3370 | 320 | 447.586 | 1887.89 | 0.0891339 | 1(Win) | true |
| Jsonifier (two-stage) | 1674.2 | 0.0312072 | 195.81ms | 3370 | 640 | 229.686 | 1919.65 | 0.0207514 | 2(Loss) | true |
| Glaze | 1393.13 | 0.0694349 | 235.002ms | 3370 | 640 | 1642.16 | 2306.96 | 0.0126671 | 3(Loss) | true |
| simdjson (ondemand) | 1154.6 | 0.142028 | 281.248ms | 3370 | 2560 | 40011.9 | 2783.55 | 0.120368 | 4(Loss) | true |
