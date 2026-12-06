
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1044.54 | 0.0509257 | 5524.41ms | 1834197 | 160 | 1.16369e+08 | 1.67464e+06 | 0.064612 | 4.83037 | 19.5502 | 3.51591 | 0.035875 | 0.106177 | 0.000825327 | 1(Win) | true |
| simdjson (ondemand) | 946.958 | 0.162212 | 6060.49ms | 1834197 | 40 | 3.59133e+08 | 1.84721e+06 | 0.114189 | 5.36191 | 21.6925 | 3.4649 | 0.0296579 | 0.111127 | 0.00398398 | 2(Loss) | true |
