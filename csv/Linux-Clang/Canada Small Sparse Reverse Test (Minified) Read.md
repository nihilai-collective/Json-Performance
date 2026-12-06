
----
### Canada Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5542.65 | 0.0499733 | 790.366ms | 4630 | 4890 | 775.02 | 796.643 | 0.136472 | 0.975767 | 5.18035 | 0.840389 | 0.000648611 | 1.24996e-05 | 1.19254e-06 | 1(Win) | true |
| simdjson (ondemand) | 4661.61 | 0.0571804 | 806.864ms | 4630 | 4890 | 1434.48 | 947.208 | 0.442611 | 1.14871 | 5.58899 | 0.818791 | 0.000658019 | 1.95665e-05 | 1.19254e-06 | 2(Loss) | true |
