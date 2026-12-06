
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3061.76 | 0.0926046 | 7150.91ms | 7351818 | 80 | 3.59752e+08 | 2.28994e+06 | 0.139773 | 1.64243 | 6.59596 | 1.14046 | 0.00958318 | 0.0537831 | 0.0022012 | 1(Win) | true |
| simdjson (ondemand) | 3029.42 | 0.192726 | 7174.61ms | 7351818 | 40 | 7.95814e+08 | 2.31438e+06 | 0.0828434 | 1.67441 | 7.1247 | 1.02385 | 0.00696622 | 0.0551912 | 0.00451701 | 2(Loss) | true |
