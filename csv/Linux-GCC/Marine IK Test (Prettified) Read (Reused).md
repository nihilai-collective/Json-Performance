
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3121.69 | 0.0978636 | 7763.81ms | 7351818 | 40 | 1.93247e+08 | 2.24598e+06 | 0.138844 | 0.793076 | 1(Win) | true |
| Jsonifier | 3086.97 | 0.0717393 | 7938.55ms | 7351818 | 40 | 1.06194e+08 | 2.27124e+06 | 0.490189 | 0.802 | 2(Loss) | true |
| simdjson (reflection) | 2726.31 | 0.0635606 | 8733.65ms | 7351818 | 80 | 2.1375e+08 | 2.5717e+06 | 0.0454483 | 0.908082 | 3(Loss) | true |
| simdjson (ondemand) | 2256.98 | 0.113941 | 5038.28ms | 7351818 | 40 | 5.01139e+08 | 3.10647e+06 | 0.327132 | 1.09689 | 4(Loss) | true |
| Glaze | 2188.38 | 0.0753353 | 5232.09ms | 7351818 | 40 | 2.33024e+08 | 3.20385e+06 | 0.294357 | 1.13129 | 5(Loss) | true |
