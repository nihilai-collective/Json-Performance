
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3194.24 | 0.300561 | 290.529ms | 8051 | 2560 | 133619 | 2403.71 | 0.297366 | 0.766213 | 1(Win) | true |
| Jsonifier (two-stage) | 2717.38 | 0.0589079 | 332.642ms | 8051 | 160 | 443.269 | 2825.53 | 0.0179202 | 0.902135 | 2(Loss) | true |
| Glaze | 1860.41 | 0.126862 | 469.241ms | 8051 | 4890 | 134046 | 4127.06 | 0.092582 | 1.32189 | 3(Loss) | true |
| simdjson (ondemand) | 1456.97 | 0.230473 | 581.594ms | 8051 | 1280 | 188820 | 5269.86 | 0.00161594 | 1.68955 | 4(Loss) | true |
