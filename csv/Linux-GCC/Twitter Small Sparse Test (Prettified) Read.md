
----
### Twitter Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7223.27 | 0.134779 | 764.638ms | 3808 | 320 | 146.934 | 502.762 | 0.139037 | 0.771891 | 3.13971 | 0.371061 | 0.00052521 | 1.06683e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6625.61 | 0.0316265 | 771.075ms | 3808 | 2560 | 76.928 | 548.114 | 0.035361 | 0.828528 | 3.36108 | 0.346639 | 0.000562241 | 1.80541e-05 | 2.15418e-06 | 2(Loss) | true |
