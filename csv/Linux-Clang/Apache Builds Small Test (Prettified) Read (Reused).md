
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3466.43 | 0.218667 | 841.661ms | 3370 | 2560 | 10522 | 927.145 | 0.24377 | 1.49612 | 6.01972 | 1.14127 | 0.000602397 | 3.12964e-05 | 5.5638e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2819.08 | 0.132732 | 858.68ms | 3370 | 4890 | 11197.2 | 1140.05 | 0.130137 | 1.8572 | 7.8549 | 1.1911 | 0.000604213 | 6.3777e-05 | 1.38962e-05 | 2(Loss) | true |
| Glaze | 2521.02 | 0.155483 | 870.489ms | 3370 | 30 | 117.868 | 1274.83 | 0.023538 | 2.07004 | 9.29733 | 1.72285 | 0.00115727 | 0 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 2069.82 | 0.372967 | 905.809ms | 3370 | 30 | 1006.13 | 1552.73 | 0.178498 | 2.46147 | 9.04481 | 1.4362 | 0.00135509 | 3.95648e-05 | 0 | 4(Loss) | true |
