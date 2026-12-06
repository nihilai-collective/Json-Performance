
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3285.44 | 0.247002 | 6690.41ms | 7351818 | 30 | 8.33534e+08 | 2.13403e+06 | 0.17319 | 1.53663 | 6.36479 | 1.06535 | 0.00990745 | 0.0538838 | 0.00184782 | 1(Win) | true |
| simdjson (ondemand) | 3104.72 | 0.121558 | 7041.95ms | 7351818 | 80 | 6.02841e+08 | 2.25825e+06 | 0.0378612 | 1.62151 | 6.72992 | 0.974293 | 0.00731334 | 0.0553581 | 0.00250749 | 2(Loss) | true |
