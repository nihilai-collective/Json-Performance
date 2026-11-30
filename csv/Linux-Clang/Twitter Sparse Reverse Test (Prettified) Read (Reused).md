
----
### Twitter Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6070.84 | 0.0640159 | 6478.15ms | 360584 | 1280 | 1.68306e+06 | 56644.5 | 0.00313348 | 0.829555 | 4.27064 | 0.658047 | 0.00133927 | 3.2066e-06 | 1.5448e-06 | 1(Win) | true |
| simdjson (ondemand) | 5053.36 | 0.0424493 | 7597.19ms | 360584 | 2560 | 2.13616e+06 | 68049.7 | 0.0556762 | 0.998263 | 4.97533 | 0.691585 | 0.00176308 | 6.08713e-06 | 4.66583e-06 | 2(Loss) | true |
