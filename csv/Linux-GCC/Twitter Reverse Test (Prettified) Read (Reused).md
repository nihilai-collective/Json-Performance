
----
### Twitter Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 961.078 | 0.180986 | 9653.51ms | 360584 | 80 | 3.35486e+07 | 357806 | 0.0322208 | 5.26223 | 20.1051 | 3.66889 | 0.0197613 | 0.000380321 | 1.20291e-05 | 1(Win) | true |
| simdjson (ondemand) | 456.815 | 0.0776906 | 9851.74ms | 360584 | 640 | 2.18902e+08 | 752777 | 0.215224 | 11.0019 | 45.8399 | 9.2192 | 0.0477539 | 8.86236e-05 | 3.62736e-05 | 2(Loss) | true |
