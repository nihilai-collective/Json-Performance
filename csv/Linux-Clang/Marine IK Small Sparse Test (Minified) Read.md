
----
### Marine IK Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4253.49 | 0.139256 | 820.291ms | 4604 | 80 | 165.31 | 1032.26 | 0.100406 | 1.2583 | 6.53236 | 1.01455 | 0.00043712 | 4.34405e-05 | 3.80104e-05 | 1(Win) | true |
| simdjson (ondemand) | 3777.67 | 0.0632679 | 831.373ms | 4604 | 4890 | 2644.22 | 1162.28 | 0.00126848 | 1.41159 | 6.92659 | 0.963076 | 0.000665199 | 2.89603e-05 | 9.94956e-06 | 2(Loss) | true |
