
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2775.95 | 0.248824 | 8506.91ms | 7351818 | 30 | 1.18488e+09 | 2.52571e+06 | 0.157664 | 1.81604 | 7.59579 | 1.34459 | 0.010282 | 0.052135 | 0.00263785 | 1(Win) | true |
| simdjson (ondemand) | 2335.43 | 0.087664 | 10132.4ms | 7351818 | 160 | 1.1082e+09 | 3.00213e+06 | 0.0847993 | 2.16106 | 8.82359 | 1.39816 | 0.0106707 | 0.0535734 | 0.00523458 | 2(Loss) | true |
