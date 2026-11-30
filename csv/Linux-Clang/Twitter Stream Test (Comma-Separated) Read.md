
----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1779.2 | 0.0701893 | 7711.88ms | 4219119 | 40 | 1.00785e+08 | 2.2615e+06 | 0.0119464 | 2.83926 | 10.2729 | 1.81732 | 0.0165557 | 0.0529949 | 0.000736025 | 1(Win) | true |
| simdjson (ondemand) | 1498.88 | 0.0752661 | 9036.79ms | 4219119 | 160 | 6.53174e+08 | 2.68445e+06 | 0.0256491 | 3.35084 | 11.95 | 1.94705 | 0.0163028 | 0.0563097 | 0.00137549 | 2(Loss) | true |
