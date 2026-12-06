
----
### Twitter Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2822.08 | 0.0564341 | 851.386ms | 3808 | 4890 | 2578.99 | 1286.85 | 0.193991 | 1.87662 | 7.00158 | 1.11949 | 0.000604529 | 3.85584e-05 | 6.17578e-06 | 1(Win) | true |
| simdjson (ondemand) | 2760.38 | 0.0546975 | 854.626ms | 3808 | 4890 | 2532.22 | 1315.62 | 0.063106 | 1.92546 | 7.10084 | 1.11607 | 0.000339453 | 6.54633e-05 | 3.36714e-05 | 2(Loss) | true |
