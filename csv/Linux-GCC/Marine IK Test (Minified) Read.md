
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 785.486 | 0.0757518 | 6912.61ms | 1834197 | 160 | 4.55325e+08 | 2.22694e+06 | 0.0222988 | 6.37502 | 25.4617 | 5.34641 | 0.0312726 | 0.0841198 | 0.000894571 | 1(Win) | true |
| Jsonifier (two-stage) | 666.422 | 0.0523844 | 8196.42ms | 1834197 | 160 | 3.02494e+08 | 2.6248e+06 | 0.113891 | 7.55559 | 30.4959 | 5.9056 | 0.0438629 | 0.148105 | 0.000493987 | 2(Loss) | true |
| simdjson (reflection) | 659.768 | 0.0933147 | 8216.1ms | 1834197 | 80 | 4.89666e+08 | 2.65128e+06 | 0.183753 | 7.53305 | 32.2946 | 5.99846 | 0.0317569 | 0.136309 | 0.000806061 | 3(Loss) | true |
| Glaze | 651.28 | 0.0851813 | 8370.02ms | 1834197 | 40 | 2.09366e+08 | 2.68583e+06 | 0.077487 | 7.7552 | 32.3325 | 6.31414 | 0.0347996 | 0.0827488 | 0.000367245 | 4(Loss) | true |
| simdjson (ondemand) | 563.952 | 0.108705 | 9664.7ms | 1834197 | 160 | 1.81898e+09 | 3.10173e+06 | 0.174508 | 8.95004 | 36.9483 | 7.13341 | 0.0370716 | 0.148067 | 0.00223392 | 5(Loss) | true |
