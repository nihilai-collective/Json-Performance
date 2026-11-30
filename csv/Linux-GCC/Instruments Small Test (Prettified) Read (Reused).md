
----
### Instruments Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3263.04 | 0.111041 | 240.366ms | 7932 | 40 | 265.064 | 2318.25 | 0.190881 | 0.749149 | 1(Win) | true |
| Jsonifier (two-stage) | 3127.25 | 0.0613017 | 251.678ms | 7932 | 80 | 175.904 | 2418.91 | 0.0118841 | 0.782864 | 2(Loss) | true |
| simdjson (reflection) | 2476.71 | 0.140127 | 314.972ms | 7932 | 30 | 549.513 | 3054.27 | 0.0862926 | 0.990452 | 3(Loss) | true |
| Glaze | 2205.74 | 0.0351814 | 366.655ms | 7932 | 160 | 232.918 | 3429.48 | 0.0602862 | 1.11329 | 4(Loss) | true |
| simdjson (ondemand) | 1796.27 | 0.143421 | 427.066ms | 7932 | 4890 | 178384 | 4211.25 | 0.834574 | 1.36932 | 5(Loss) | true |
