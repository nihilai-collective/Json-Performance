
----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7202.77 | 0.0835891 | 6245.16ms | 7351818 | 80 | 5.29639e+07 | 973409 | 0.012162 | 0.702447 | 2.8713 | 0.436856 | 0.00248936 | 0.0635573 | 4.49719e-06 | 1(Win) | true |
| simdjson (ondemand) | 6172.78 | 0.105614 | 7295.18ms | 7351818 | 320 | 4.60494e+08 | 1.13583e+06 | 0.686097 | 0.817814 | 4.06918 | 0.606494 | 0.000778257 | 0.0847642 | 1.4317e-05 | 2(Loss) | true |
