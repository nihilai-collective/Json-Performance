
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2657.61 | 0.0728048 | 8958.82ms | 7351818 | 160 | 5.90266e+08 | 2.63818e+06 | 0.033287 | 1.88837 | 7.73439 | 1.34344 | 0.0113116 | 0.0549638 | 0.00059304 | 1(Win) | true |
| simdjson (reflection) | 2629.64 | 0.071988 | 9034.85ms | 7351818 | 160 | 5.89436e+08 | 2.66623e+06 | 0.0289082 | 1.90328 | 8.32149 | 1.35863 | 0.00663313 | 0.0521006 | 0.00049412 | 2(Loss) | true |
| Jsonifier | 2501.74 | 0.0978505 | 9445.42ms | 7351818 | 160 | 1.20324e+09 | 2.80254e+06 | 0.00947287 | 1.99902 | 7.69388 | 1.66697 | 0.00790864 | 0.0276245 | 0.00108723 | 3(Loss) | true |
| simdjson (ondemand) | 2230.58 | 0.145167 | 5048.64ms | 7351818 | 40 | 8.32817e+08 | 3.14324e+06 | 0.202711 | 2.24615 | 9.4868 | 1.64462 | 0.00790706 | 0.0536568 | 0.000937965 | 4(Loss) | true |
| Glaze | 2152.14 | 0.174097 | 5275.29ms | 7351818 | 30 | 9.65054e+08 | 3.25781e+06 | 0.0572932 | 2.33517 | 10.4905 | 2.065 | 0.00876391 | 0.027623 | 0.000341349 | 5(Loss) | true |
