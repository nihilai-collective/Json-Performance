
----
### Random Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4326.63 | 0.0204246 | 8972.37ms | 676745 | 2560 | 2.37628e+06 | 149168 | 0.0703522 | 1.16816 | 5.56617 | 0.911855 | 0.00343372 | 7.97216e-05 | 1.24291e-05 | 1(Win) | true |
| simdjson (ondemand) | 3532.44 | 0.0150454 | 5327.44ms | 676745 | 1280 | 967200 | 182705 | 0.038451 | 1.4306 | 6.34646 | 0.964383 | 0.00373004 | 0.00375115 | 3.21276e-06 | 2(Loss) | true |
