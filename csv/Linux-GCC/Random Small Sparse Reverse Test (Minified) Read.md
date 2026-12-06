
----
### Random Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1740.94 | 0.037402 | 996.62ms | 5094 | 4890 | 5326.58 | 2790.45 | 0.0828096 | 2.99856 | 13.0102 | 2.36357 | 0.00356428 | 6.19037e-05 | 2.19594e-05 | 1(Win) | true |
| simdjson (ondemand) | 1439.21 | 0.0515824 | 1075.89ms | 5094 | 2560 | 7760.94 | 3375.48 | 0.0441104 | 3.60358 | 14.5595 | 2.48587 | 0.0054495 | 6.09633e-05 | 2.08579e-05 | 2(Loss) | true |
