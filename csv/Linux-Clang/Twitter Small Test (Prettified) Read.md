
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2596.35 | 0.0921793 | 856.335ms | 3808 | 4890 | 8129.12 | 1398.73 | 0.180958 | 2.03606 | 7.62815 | 1.28493 | 0.000452121 | 3.90954e-05 | 1.19756e-05 | 1(Win) | true |
| simdjson (ondemand) | 2575.65 | 0.123618 | 854.764ms | 3808 | 1280 | 3888.59 | 1409.97 | 0.737991 | 2.06826 | 7.85242 | 1.19617 | 0.000366621 | 2.13367e-05 | 2.46192e-06 | 2(Loss) | true |
