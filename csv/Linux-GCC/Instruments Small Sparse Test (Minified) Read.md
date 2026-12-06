
----
### Instruments Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4903.25 | 0.0423746 | 806.016ms | 4669 | 640 | 94.7698 | 908.112 | 0.147067 | 1.09761 | 4.96102 | 0.736774 | 0.000865081 | 1.30515e-05 | 3.34654e-07 | 1(Win) | true |
| simdjson (ondemand) | 4354.44 | 0.0978577 | 817.156ms | 4669 | 320 | 320.422 | 1022.57 | 0.06636 | 1.23077 | 5.52838 | 0.698008 | 0.00121413 | 1.80713e-05 | 7.36239e-06 | 2(Loss) | true |
