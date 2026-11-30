
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2696.04 | 0.0437608 | 7415.59ms | 183677 | 640 | 517380 | 64972.4 | 0.00570226 | 1.87744 | 8.06048 | 1.51576 | 0.00185176 | 5.98027e-06 | 3.14751e-06 | 1(Win) | true |
| simdjson (ondemand) | 2575.47 | 0.0564791 | 7744.63ms | 183677 | 1280 | 1.88878e+06 | 68014 | 0.168223 | 1.96156 | 9.1061 | 1.37363 | 0.00431558 | 8.82579e-06 | 5.54217e-06 | 2(Loss) | true |
