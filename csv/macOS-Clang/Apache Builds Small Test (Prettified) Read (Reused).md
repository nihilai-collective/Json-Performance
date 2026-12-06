
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2181.63 | 0.10752 | 174.172ms | 3370 | 160 | 401.416 | 1473.16 | 0.0538519 | 1(Win) | true |
| Jsonifier (two-stage) | 2043.76 | 0.0728848 | 184.305ms | 3370 | 320 | 420.362 | 1572.53 | 0.00894337 | 2(Loss) | true |
| Glaze | 1909.28 | 0.192292 | 192.212ms | 3370 | 2560 | 26821.4 | 1683.29 | 0.148157 | 3(Loss) | true |
| simdjson (ondemand) | 1564.92 | 0.161689 | 230.77ms | 3370 | 2560 | 28227.5 | 2053.7 | 0.0235911 | 4(Loss) | true |
