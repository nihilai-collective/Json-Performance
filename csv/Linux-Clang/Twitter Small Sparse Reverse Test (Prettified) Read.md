
----
### Twitter Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5082 | 0.0719692 | 793.049ms | 3808 | 640 | 169.277 | 714.598 | 0.0649825 | 1.0581 | 4.29884 | 0.663078 | 0.000975742 | 2.01057e-05 | 4.1032e-07 | 1(Win) | true |
| simdjson (ondemand) | 4537.67 | 0.0847316 | 801.079ms | 3808 | 2560 | 1177.22 | 800.321 | 0.306988 | 1.17699 | 4.8624 | 0.670431 | 0.000789149 | 2.95431e-05 | 3.5903e-06 | 2(Loss) | true |
