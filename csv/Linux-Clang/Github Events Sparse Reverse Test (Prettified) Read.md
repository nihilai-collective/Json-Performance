
----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6167.37 | 0.026779 | 1734.48ms | 65103 | 4890 | 35538.5 | 10067 | 0.0660458 | 0.829304 | 3.81654 | 0.607207 | 0.00142848 | 3.47098e-06 | 9.95748e-07 | 1(Win) | true |
| simdjson (ondemand) | 4750.15 | 0.0805774 | 2028.21ms | 65103 | 640 | 70989.4 | 13070.5 | 0.20461 | 1.06952 | 5.07841 | 0.787798 | 0.00180104 | 5.6401e-06 | 2.08804e-06 | 2(Loss) | true |
