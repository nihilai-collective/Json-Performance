
----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4649.69 | 0.0393614 | 1247.07ms | 25388 | 2560 | 10754.5 | 5207.21 | 0.00970615 | 1.09566 | 5.36013 | 0.865527 | 0.00134126 | 5.53903e-06 | 6.30834e-07 | 1(Win) | true |
| simdjson (ondemand) | 4180.9 | 0.116295 | 1303.17ms | 25388 | 30 | 1360.69 | 5791.07 | 0.0155388 | 1.21879 | 5.86978 | 0.903301 | 0.00120398 | 3.93887e-06 | 0 | 2(Loss) | true |
