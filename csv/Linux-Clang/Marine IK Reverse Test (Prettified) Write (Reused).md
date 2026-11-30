
----
### Marine IK Reverse Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6316.71 | 0.0782274 | 9546.97ms | 10018896 | 320 | 4.48049e+08 | 1.51262e+06 | 0.178906 | 0.789741 | 3.30086 | 0.51408 | 0.000897123 | 0.0247946 | 0.000323179 | 1(Win) | true |
| Glaze | 4062.56 | 0.189067 | 7292.99ms | 9930228 | 30 | 5.82736e+08 | 2.33109e+06 | 0.0607585 | 1.24 | 4.21647 | 0.484654 | 0.0010685 | 0.0219785 | 0.000187649 | 2(Loss) | true |
