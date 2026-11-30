
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 881.864 | 0.0606094 | 6904ms | 1834197 | 160 | 2.31253e+08 | 1.98356e+06 | 0.137037 | 5.70365 | 22.4879 | 4.65679 | 0.0303491 | 0.0570976 | 0.000139104 | 1(Win) | true |
| simdjson (reflection) | 742.047 | 0.0645389 | 8060.08ms | 1834197 | 160 | 3.70333e+08 | 2.3573e+06 | 0.0257039 | 6.74566 | 29.2819 | 5.29401 | 0.0265519 | 0.111907 | 0.000343137 | 2(Loss) | true |
| Jsonifier (two-stage) | 729.31 | 0.123365 | 8164.84ms | 1834197 | 40 | 3.50194e+08 | 2.39847e+06 | 0.149139 | 6.87793 | 27.5217 | 5.21586 | 0.0428815 | 0.120985 | 0.000239165 | 3(Loss) | true |
| Glaze | 710.36 | 0.129268 | 8419.01ms | 1834197 | 40 | 4.05301e+08 | 2.46245e+06 | 0.156913 | 7.05721 | 29.3539 | 5.62366 | 0.0334194 | 0.0586135 | 0.000482077 | 4(Loss) | true |
| simdjson (ondemand) | 621.513 | 0.0612604 | 9470.24ms | 1834197 | 160 | 4.75632e+08 | 2.81447e+06 | 0.288301 | 8.05764 | 33.9553 | 6.44118 | 0.0318974 | 0.119235 | 0.00105645 | 5(Loss) | true |
