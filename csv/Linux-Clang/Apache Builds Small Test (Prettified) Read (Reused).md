
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3370.85 | 0.119817 | 106.553ms | 3370 | 30 | 39.1506 | 953.433 | 0.0699717 | 0.713126 | 1(Win) | true |
| Jsonifier (two-stage) | 2848.24 | 0.392191 | 120.739ms | 3370 | 1280 | 25067.6 | 1128.38 | 0.761121 | 0.847308 | 2(Loss) | true |
| Glaze | 2551.51 | 0.200356 | 138.112ms | 3370 | 40 | 254.759 | 1259.6 | 0.158529 | 0.948761 | 3(Loss) | true |
| simdjson (ondemand) | 2044.26 | 0.147204 | 173.274ms | 3370 | 40 | 214.233 | 1572.15 | 0.208408 | 1.18812 | 4(Loss) | true |
