
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2165.19 | 0.134235 | 8545.16ms | 5373214 | 80 | 8.07421e+08 | 2.36668e+06 | 0.111048 | 2.30422 | 12.4317 | 2.47532 | 0.00299295 | 0.0281599 | 0.000449363 | 1(Win) | true |
| Jsonifier (two-stage) | 2139 | 0.174045 | 8612.76ms | 5373214 | 40 | 6.95395e+08 | 2.39566e+06 | 0.312415 | 2.31492 | 12.2244 | 2.20202 | 0.00437197 | 0.0523943 | 0.00101172 | 2(Loss) | true |
| simdjson (ondemand) | 2108.63 | 0.222501 | 8805.05ms | 5373214 | 30 | 8.77107e+08 | 2.43016e+06 | 0.0770639 | 2.37322 | 11.727 | 1.80429 | 0.00481398 | 0.0505548 | 0.000298971 | 3(Loss) | true |
| Glaze | 1916.25 | 0.0770831 | 9553.95ms | 5373214 | 160 | 6.79836e+08 | 2.67413e+06 | 0.202003 | 2.60516 | 13.9463 | 2.50105 | 0.00447152 | 0.0295906 | 0.000628315 | 4(Loss) | true |
