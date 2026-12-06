
----
### Random Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1437.2 | 0.0958472 | 7024.48ms | 728486 | 80 | 1.71735e+07 | 483398 | 0.00961258 | 3.52528 | 16.7871 | 3.18369 | 0.00642118 | 0.0213335 | 9.71192e-06 | 1(Win) | true |
| simdjson (ondemand) | 820.702 | 0.128591 | 5782.8ms | 728486 | 160 | 1.89588e+08 | 846518 | 0.024791 | 6.11474 | 26.2939 | 5.06027 | 0.0187281 | 0.0344649 | 1.65583e-05 | 2(Loss) | true |
