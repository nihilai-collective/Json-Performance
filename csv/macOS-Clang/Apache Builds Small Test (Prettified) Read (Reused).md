
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2120.15 | 0.141796 | 179.662ms | 3370 | 160 | 739.217 | 1515.88 | 0.151958 | 1(Win) | true |
| Jsonifier (two-stage) | 2086.71 | 0.0411009 | 180.536ms | 3370 | 640 | 256.461 | 1540.17 | 0.0207929 | 2(Loss) | true |
| Glaze | 1923.05 | 0.124142 | 191.626ms | 3370 | 320 | 1377.41 | 1671.24 | 0.026185 | 3(Loss) | true |
| simdjson (ondemand) | 1507.8 | 0.148966 | 239.258ms | 3370 | 2560 | 25809.9 | 2131.51 | 0.167047 | 4(Loss) | true |
