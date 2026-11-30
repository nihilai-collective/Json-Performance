
----
### Marine IK Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2711.67 | 0.0611405 | 8764.31ms | 7351818 | 80 | 1.99924e+08 | 2.58558e+06 | 0.242482 | 1.86003 | 7.82068 | 1.37667 | 0.00999858 | 0.0522228 | 0.00325196 | 1(Win) | true |
| simdjson (ondemand) | 2340.16 | 0.0737702 | 10083.5ms | 7351818 | 160 | 7.81589e+08 | 2.99605e+06 | 0.19083 | 2.15555 | 9.35371 | 1.43391 | 0.00947177 | 0.0536494 | 0.00132729 | 2(Loss) | true |
