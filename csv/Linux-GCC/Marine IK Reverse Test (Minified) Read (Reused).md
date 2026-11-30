
----
### Marine IK Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 860.71 | 0.0974617 | 6991.87ms | 1834197 | 80 | 3.1386e+08 | 2.03231e+06 | 0.0554407 | 5.83649 | 23.4168 | 4.7994 | 0.031687 | 0.0556965 | 0.00515863 | 1(Win) | true |
| simdjson (reflection) | 752.864 | 0.0634062 | 7905.38ms | 1834197 | 160 | 3.4725e+08 | 2.32343e+06 | 0.635053 | 6.62898 | 29.2205 | 5.23314 | 0.0260315 | 0.11162 | 0.000410302 | 2(Loss) | true |
| Jsonifier (two-stage) | 727.908 | 0.0635429 | 8232.21ms | 1834197 | 40 | 9.3268e+07 | 2.40309e+06 | 0.0590513 | 6.93286 | 27.7064 | 5.28855 | 0.0397495 | 0.119395 | 0.0145994 | 3(Loss) | true |
| Glaze | 703.629 | 0.159697 | 8467.93ms | 1834197 | 40 | 6.3046e+08 | 2.48601e+06 | 0.171591 | 7.13633 | 29.3645 | 5.62321 | 0.0329472 | 0.0578154 | 0.00197942 | 4(Loss) | true |
| simdjson (ondemand) | 599.07 | 0.0958806 | 9772.31ms | 1834197 | 80 | 6.27029e+08 | 2.9199e+06 | 0.167296 | 8.35129 | 34.5162 | 6.44817 | 0.0317913 | 0.119054 | 0.00671111 | 5(Loss) | true |
