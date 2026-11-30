
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 14969.7 | 0.255779 | 1253.01ms | 78778 | 2560 | 421845 | 5018.71 | 0.856608 | 0.334164 | 1.13343 | 0.1792 | 2.98009e-05 | 1.79797e-05 | 9.86752e-06 | 1(Win) | true |
| Glaze | 4254.77 | 0.243406 | 2510.14ms | 78778 | 2560 | 4.72889e+06 | 17657.5 | 0.465967 | 1.17976 | 3.01898 | 0.488462 | 0.00036667 | 0.000123746 | 4.95955e-05 | 2(Loss) | true |
