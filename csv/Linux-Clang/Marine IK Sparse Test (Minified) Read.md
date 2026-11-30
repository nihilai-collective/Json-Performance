
----
### Marine IK Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4390.78 | 0.25498 | 5187.54ms | 1834197 | 30 | 3.09558e+07 | 398386 | 0.063689 | 1.15316 | 6.02484 | 0.923116 | 0.00621736 | 0.0755298 | 5.12486e-06 | 1(Win) | true |
| simdjson (ondemand) | 4324.74 | 0.0436999 | 5244.06ms | 1834197 | 80 | 2.49933e+06 | 404470 | 0.117001 | 1.16924 | 6.37319 | 0.867838 | 0.0034282 | 0.0755148 | 3.42793e-06 | 2(Loss) | true |
