
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3225.86 | 0.0540713 | 104.921ms | 3370 | 160 | 46.4325 | 996.288 | 0.00501888 | 0.746942 | 1(Win) | true |
| Jsonifier (two-stage) | 3100.12 | 0.256024 | 113.434ms | 3370 | 4890 | 34448.8 | 1036.7 | 0.439528 | 0.777389 | 2(Loss) | true |
| Glaze | 2568.85 | 0.0449607 | 135.975ms | 3370 | 40 | 12.6564 | 1251.1 | 0.00799361 | 0.942767 | 3(Loss) | true |
| simdjson (ondemand) | 2034.59 | 0.0703081 | 167.568ms | 3370 | 320 | 394.7 | 1579.62 | 0.208752 | 1.19437 | 4(Loss) | true |
