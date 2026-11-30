
----
### Google Maps Response Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3341.48 | 0.118384 | 274.321ms | 9378 | 80 | 803.189 | 2676.53 | 0.131527 | 0.733135 | 1(Win) | true |
| Jsonifier (two-stage) | 3216.01 | 0.180705 | 291.882ms | 9378 | 40 | 1010.15 | 2780.95 | 0.448493 | 0.762415 | 2(Loss) | true |
| Glaze | 2366.35 | 0.109396 | 382.949ms | 9378 | 40 | 683.794 | 3779.47 | 0.261915 | 1.03868 | 3(Loss) | true |
| simdjson (ondemand) | 1961.2 | 0.16237 | 460.464ms | 9378 | 4890 | 268102 | 4560.25 | 0.200048 | 1.25459 | 4(Loss) | true |
