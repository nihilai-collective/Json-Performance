
----
### Marine IK Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4351.15 | 0.0591411 | 817.366ms | 4604 | 4890 | 1741.61 | 1009.09 | 0.0197319 | 1.22762 | 6.17854 | 0.971981 | 0.000507383 | 3.1048e-05 | 8.7947e-06 | 1(Win) | true |
| simdjson (ondemand) | 3340.25 | 0.117948 | 849.38ms | 4604 | 1280 | 3076.84 | 1314.49 | 0.0695485 | 1.58878 | 6.96829 | 0.960035 | 0.000527055 | 1.34055e-05 | 1.86658e-06 | 2(Loss) | true |
