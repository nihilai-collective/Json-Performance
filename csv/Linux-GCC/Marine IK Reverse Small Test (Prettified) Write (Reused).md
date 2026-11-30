
----
### Marine IK Reverse Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10221.8 | 0.069147 | 957.46ms | 24893 | 4890 | 12611.3 | 2322.48 | 0.192863 | 0.509381 | 1.48251 | 0.212028 | 7.36485e-05 | 1.31031e-05 | 5.71772e-06 | 1(Win) | true |
| Glaze | 3766.86 | 0.0924768 | 1350.77ms | 24579 | 4890 | 161936 | 6222.78 | 0.319345 | 1.35945 | 3.77273 | 0.441597 | 0.000259919 | 1.71393e-05 | 5.55781e-06 | 2(Loss) | true |
| simdjson (reflection) | 536.011 | 0.112527 | 5170.32ms | 24893 | 4890 | 1.21459e+07 | 44289.8 | 0.188885 | 9.46296 | 35.5984 | 5.71235 | 0.00822505 | 0.00014724 | 9.8984e-05 | 3(Loss) | true |
