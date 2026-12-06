
----
### Random Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2712.9 | 0.141139 | 929.77ms | 5094 | 1280 | 8176.27 | 1790.71 | 0.256666 | 1.91651 | 8.5477 | 1.38889 | 0.00141665 | 3.20536e-05 | 7.51497e-06 | 1(Win) | true |
| simdjson (ondemand) | 2264.24 | 0.0517998 | 968.103ms | 5094 | 4890 | 6040.02 | 2145.54 | 0.172158 | 2.28248 | 9.41323 | 1.38418 | 0.00136726 | 5.61228e-05 | 2.09557e-05 | 2(Loss) | true |
