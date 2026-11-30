
----
### Github Events Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3755.97 | 0.104643 | 767.782ms | 2158 | 4890 | 1607.64 | 547.936 | 0.00291626 | 1.45698 | 5.54727 | 0.950418 | 0.000701911 | 5.39203e-05 | 1.19402e-05 | 1(Win) | true |
| simdjson (ondemand) | 3158.89 | 0.0632878 | 777.15ms | 2158 | 4890 | 831.348 | 651.504 | 0.0272249 | 1.72789 | 6.90454 | 1.14504 | 0.000562514 | 3.75262e-05 | 1.0424e-05 | 2(Loss) | true |
