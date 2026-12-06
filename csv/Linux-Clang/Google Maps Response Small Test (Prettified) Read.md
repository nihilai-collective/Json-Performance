
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3454.61 | 0.112337 | 266.355ms | 9378 | 40 | 338.317 | 2588.88 | 0.0498681 | 0.709728 | 1(Win) | true |
| Jsonifier | 3282.44 | 0.121832 | 278.792ms | 9378 | 30 | 330.575 | 2724.67 | 0.161227 | 0.746701 | 2(Loss) | true |
| Glaze | 2431.17 | 0.0726104 | 365.177ms | 9378 | 40 | 285.395 | 3678.7 | 0.0018122 | 1.01124 | 3(Loss) | true |
| simdjson (ondemand) | 2111.19 | 0.088442 | 438.968ms | 9378 | 80 | 1122.98 | 4236.26 | 0.0309729 | 1.16514 | 4(Loss) | true |
