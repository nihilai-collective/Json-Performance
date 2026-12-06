
----
### Marine IK Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3007.21 | 0.128797 | 8039.02ms | 7351818 | 40 | 3.60689e+08 | 2.33148e+06 | 0.306586 | 0.82324 | 1(Win) | true |
| Jsonifier | 2937.71 | 0.13528 | 8105.31ms | 7351818 | 40 | 4.16966e+08 | 2.38664e+06 | 0.350659 | 0.842738 | 2(Loss) | true |
| simdjson (reflection) | 2699.52 | 0.0965329 | 8838.25ms | 7351818 | 40 | 2.51436e+08 | 2.59722e+06 | 0.22233 | 0.917092 | 3(Loss) | true |
| simdjson (ondemand) | 2200.74 | 0.207601 | 5148.27ms | 7351818 | 80 | 3.49948e+09 | 3.18586e+06 | 1.50311 | 1.12492 | 4(Loss) | true |
| Glaze | 2094.53 | 0.0745546 | 5303.02ms | 7351818 | 80 | 4.98262e+08 | 3.34741e+06 | 0.192466 | 1.182 | 5(Loss) | true |
