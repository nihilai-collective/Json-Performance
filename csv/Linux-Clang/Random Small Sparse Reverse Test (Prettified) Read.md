
----
### Random Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2443.83 | 0.0326719 | 1030.59ms | 8051 | 4890 | 5152.48 | 3141.8 | 0.24431 | 2.13162 | 8.97168 | 1.58428 | 0.00259214 | 6.69302e-05 | 3.52304e-05 | 1(Win) | true |
| simdjson (ondemand) | 2257.15 | 0.116104 | 1059.94ms | 8051 | 640 | 9982.92 | 3401.65 | 0.21188 | 2.32499 | 9.94311 | 1.55583 | 0.0025781 | 2.8335e-05 | 8.15116e-06 | 2(Loss) | true |
