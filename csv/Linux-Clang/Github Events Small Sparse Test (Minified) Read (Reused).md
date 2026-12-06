
----
### Github Events Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5078.89 | 0.166279 | 741.192ms | 1691 | 2560 | 713.617 | 317.523 | 0.144098 | 1.14404 | 4.123 | 0.635128 | 0.00117857 | 5.86746e-05 | 6.23706e-06 | 1(Win) | true |
| simdjson (ondemand) | 4408.38 | 0.0468798 | 747.143ms | 1691 | 2560 | 75.2908 | 365.818 | 0.0744778 | 1.2941 | 4.76109 | 0.636902 | 0.000665749 | 3.02613e-05 | 6.93007e-07 | 2(Loss) | true |
