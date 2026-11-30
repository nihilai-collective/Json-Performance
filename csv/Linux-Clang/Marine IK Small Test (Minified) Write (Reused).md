
----
### Marine IK Small Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2555.51 | 0.21886 | 925.921ms | 4918 | 2560 | 41304.2 | 1835.31 | 0.0539892 | 2.0164 | 7.74705 | 0.93839 | 0.000584587 | 7.39471e-05 | 2.48608e-05 | 1(Win) | true |
| Glaze | 850.544 | 0.0875596 | 1259.46ms | 4604 | 2560 | 52302.8 | 5162.25 | 0.404296 | 5.95168 | 12.4371 | 0.97091 | 0.000972999 | 7.09302e-05 | 1.20479e-05 | 2(Loss) | true |
