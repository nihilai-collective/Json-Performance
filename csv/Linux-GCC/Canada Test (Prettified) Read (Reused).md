
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2271.72 | 0.130632 | 7992.09ms | 5212421 | 80 | 6.53674e+08 | 2.18819e+06 | 0.000997981 | 2.21766 | 9.78432 | 1.8078 | 0.00992217 | 0.0512904 | 0.00151886 | 1(Win) | true |
| simdjson (ondemand) | 2122.22 | 0.0857319 | 8472.07ms | 5212421 | 80 | 3.22608e+08 | 2.34234e+06 | 0.00698549 | 2.37338 | 10.8697 | 1.78262 | 0.00997524 | 0.0516167 | 0.00125507 | 2(Loss) | true |
