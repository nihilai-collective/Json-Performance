
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3433.91 | 0.14413 | 6655.95ms | 7351818 | 30 | 2.59803e+08 | 2.04177e+06 | 0.134903 | 1.46392 | 6.06313 | 0.993384 | 0.0097061 | 0.0507465 | 0.00193548 | 1(Win) | true |
| simdjson (ondemand) | 3261.59 | 0.0766511 | 7036.35ms | 7351818 | 160 | 4.34397e+08 | 2.14964e+06 | 0.0710188 | 1.5521 | 6.42815 | 0.90233 | 0.00716632 | 0.0519369 | 0.00270458 | 2(Loss) | true |
