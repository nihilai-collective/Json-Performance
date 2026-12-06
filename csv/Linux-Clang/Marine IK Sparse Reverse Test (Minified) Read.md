
----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3133.13 | 0.0591114 | 7194.07ms | 1834197 | 320 | 3.4852e+07 | 558300 | 0.0072374 | 1.63733 | 8.48839 | 1.62441 | 0.00644635 | 0.113204 | 2.80266e-06 | 1(Win) | true |
| simdjson (ondemand) | 2443.81 | 0.0516519 | 9228.72ms | 1834197 | 320 | 4.374e+07 | 715778 | 0.12225 | 2.08302 | 12.6949 | 2.2722 | 0.00434348 | 0.150611 | 2.70214e-06 | 2(Loss) | true |
