
----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4389.94 | 0.0813431 | 5165.19ms | 1834197 | 320 | 3.36176e+07 | 398462 | 0.296005 | 1.15261 | 6.03356 | 0.923127 | 0.00641456 | 0.0754973 | 3.17407e-06 | 1(Win) | true |
| simdjson (ondemand) | 4293.59 | 0.173848 | 5285.27ms | 1834197 | 30 | 1.50492e+07 | 407404 | 0.549664 | 1.1857 | 6.38411 | 0.869877 | 0.00440349 | 0.0754551 | 1.47203e-06 | 2(Loss) | true |
