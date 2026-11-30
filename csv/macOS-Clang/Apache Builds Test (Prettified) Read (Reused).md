
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1612.22 | 0.251785 | 9067.78ms | 124597 | 2560 | 8.81591e+07 | 73702.7 | 1.15813 | 1(Win) | true |
| Jsonifier (two-stage) | 1585.94 | 0.239208 | 9452.94ms | 124597 | 2560 | 8.22309e+07 | 74924.2 | 1.03481 | 2(Loss) | true |
| Glaze | 1325.28 | 0.518222 | 5221.3ms | 124597 | 640 | 1.38169e+08 | 89660 | 0.799785 | 3(Loss) | true |
| simdjson (ondemand) | 1065.75 | 0.983793 | 6509.29ms | 124597 | 160 | 1.925e+08 | 111494 | 0.778072 | 4(Loss) | true |
