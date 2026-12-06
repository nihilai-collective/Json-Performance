
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 944.846 | 0.136518 | 6095.72ms | 1834197 | 40 | 2.55509e+08 | 1.85133e+06 | 0.0529777 | 5.35696 | 21.622 | 4.01224 | 0.0344612 | 0.106216 | 0.00105229 | 1(Win) | true |
| simdjson (ondemand) | 927.231 | 0.120126 | 6202.28ms | 1834197 | 40 | 2.05423e+08 | 1.88651e+06 | 0.143338 | 5.47201 | 23.726 | 3.65085 | 0.0281048 | 0.110837 | 0.000843053 | 2(Loss) | true |
