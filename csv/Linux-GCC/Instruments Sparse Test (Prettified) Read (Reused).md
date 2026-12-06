
----
### Instruments Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7795.27 | 0.024607 | 2994.14ms | 183677 | 2560 | 78271.9 | 22471.1 | 0.0574836 | 0.656157 | 3.62391 | 0.47681 | 0.000416511 | 1.20584e-06 | 3.29638e-07 | 1(Win) | true |
| simdjson (ondemand) | 6721.06 | 0.0902637 | 3352.12ms | 183677 | 160 | 88548.4 | 26062.6 | 0.00827405 | 0.758274 | 3.96703 | 0.451918 | 0.000672784 | 2.65412e-06 | 1.66733e-06 | 2(Loss) | true |
