
----
### Twitter Partial Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Partial%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 8040.5 | 0.273894 | 49.7067ms | 3808 | 80 | 122.429 | 451.663 | 0.438113 | 0.288971 | 1(Win) | true |
| Jsonifier | 7681.84 | 0.307071 | 52.3244ms | 3808 | 40 | 84.2949 | 472.75 | 0.0669391 | 0.302967 | 2(Loss) | true |
| simdjson (ondemand) | 7322.13 | 0.161506 | 53.1248ms | 3808 | 40 | 25.666 | 495.975 | 0.38625 | 0.320358 | 3(Loss) | true |
| Glaze | 3648.28 | 0.283243 | 101.841ms | 3808 | 4890 | 38872.8 | 995.427 | 0.155077 | 0.660057 | 4(Loss) | true |
