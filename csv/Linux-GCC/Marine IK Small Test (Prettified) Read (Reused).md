
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2931.42 | 0.0545581 | 1416.38ms | 18245 | 1280 | 13423.3 | 5935.62 | 0.10182 | 1.76627 | 7.05755 | 1.2353 | 0.00122705 | 2.65912e-05 | 8.99219e-06 | 1(Win) | true |
| simdjson (reflection) | 2673.51 | 0.0864126 | 1479.99ms | 18245 | 640 | 20242.2 | 6508.21 | 0.206391 | 1.93709 | 7.55252 | 1.26331 | 0.000842782 | 2.34653e-05 | 8.30707e-06 | 2(Loss) | true |
| Jsonifier | 2583.31 | 0.0438756 | 1490.68ms | 18245 | 4890 | 42706.2 | 6735.47 | 0.178416 | 1.99584 | 7.14662 | 1.57051 | 0.00188751 | 4.02049e-05 | 2.06236e-05 | 3(Loss) | true |
| simdjson (ondemand) | 2089.28 | 0.0285501 | 1657.45ms | 18245 | 4890 | 27645.2 | 8328.14 | 0.200582 | 2.46478 | 9.49014 | 1.71868 | 0.00130532 | 2.71918e-05 | 1.04239e-05 | 4(Loss) | true |
| Glaze | 2053.1 | 0.0433186 | 1659.23ms | 18245 | 2560 | 34503.1 | 8474.9 | 0.167877 | 2.49093 | 10.7721 | 2.08139 | 0.00318912 | 2.59489e-05 | 1.1176e-05 | 5(Loss) | true |
