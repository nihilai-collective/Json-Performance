
----
### Random Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2064.76 | 0.112272 | 947.335ms | 4926 | 1280 | 8352.29 | 2275.23 | 0.189833 | 2.51885 | 11.3634 | 2.16058 | 0.00331452 | 3.04507e-05 | 5.8681e-06 | 1(Win) | true |
| simdjson (ondemand) | 1482.72 | 0.0445497 | 1037.97ms | 4926 | 2560 | 5100.37 | 3168.37 | 0.250842 | 3.49861 | 13.9801 | 2.48884 | 0.00763598 | 4.44072e-05 | 9.27794e-06 | 2(Loss) | true |
