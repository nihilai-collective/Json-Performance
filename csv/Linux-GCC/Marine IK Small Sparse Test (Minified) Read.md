
----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4264.43 | 0.0612465 | 819.321ms | 4604 | 4890 | 1944.55 | 1029.61 | 0.286467 | 1.24978 | 6.22502 | 0.990226 | 0.00059724 | 2.18535e-05 | 1.82112e-06 | 1(Win) | true |
| simdjson (ondemand) | 3828 | 0.0881989 | 831.588ms | 4604 | 80 | 81.8734 | 1147 | 0.0545197 | 1.39276 | 7.04996 | 0.978497 | 0.00043712 | 1.62902e-05 | 0 | 2(Loss) | true |
