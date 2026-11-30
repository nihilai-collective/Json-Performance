
----
### Random Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2360.17 | 0.0500081 | 1094.56ms | 8150 | 640 | 1735.76 | 3293.18 | 0.161008 | 2.20991 | 9.28356 | 1.61963 | 0.00252722 | 3.10583e-05 | 1.43788e-05 | 1(Win) | true |
| simdjson (ondemand) | 1963.86 | 0.200601 | 1152.74ms | 8150 | 30 | 1890.96 | 3957.73 | 0.15641 | 2.60755 | 10.7383 | 1.73485 | 0.002818 | 0.000110429 | 7.36196e-05 | 2(Loss) | true |
