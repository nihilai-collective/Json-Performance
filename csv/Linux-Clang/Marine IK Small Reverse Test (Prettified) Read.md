
----
### Marine IK Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1382.37 | 0.0831716 | 1994.23ms | 18245 | 80 | 8767.55 | 12586.9 | 0.0648912 | 3.7392 | 16.6463 | 3.47717 | 0.00390723 | 5.48095e-06 | 6.85119e-07 | 1(Win) | true |
| simdjson (ondemand) | 874.338 | 0.0583005 | 2709.94ms | 18245 | 640 | 86149.7 | 19900.5 | 0.00434995 | 5.81957 | 28.8314 | 5.64429 | 0.00585117 | 3.69108e-05 | 2.04679e-05 | 2(Loss) | true |
