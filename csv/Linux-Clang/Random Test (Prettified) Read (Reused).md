
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3189.7 | 0.0678646 | 7499.04ms | 728486 | 1280 | 2.79665e+07 | 217807 | 0.0464248 | 1.55987 | 8.11826 | 1.56153 | 0.00348393 | 0.00730758 | 2.36986e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 2207.39 | 0.0843847 | 5002.41ms | 728486 | 640 | 4.51432e+07 | 314733 | 0.379952 | 2.26993 | 10.4563 | 1.65205 | 0.0119828 | 0.031909 | 5.07946e-05 | 2(Loss) | true |
| Glaze | 1869.15 | 0.183809 | 5714.8ms | 728486 | 80 | 3.73403e+07 | 371686 | 0.0039178 | 2.67305 | 12.3019 | 2.37954 | 0.00898231 | 0.010268 | 2.68022e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1534.93 | 0.108753 | 6659.13ms | 728486 | 640 | 1.55069e+08 | 452618 | 0.125351 | 3.25255 | 14.1046 | 2.2549 | 0.00277712 | 0.0330961 | 7.34614e-05 | 4(Loss) | true |
