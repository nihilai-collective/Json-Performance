
----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8408.38 | 0.0658631 | 6710.51ms | 2251027 | 160 | 4.5242e+06 | 255310 | 0.0328316 | 0.599613 | 3.10729 | 0.407782 | 0.002118 | 0.0497523 | 1.5243e-06 | 1(Win) | true |
| simdjson (ondemand) | 7478.2 | 0.0620535 | 7470.53ms | 2251027 | 30 | 951967 | 287067 | 0.0184544 | 0.675416 | 3.49939 | 0.39345 | 0.00208375 | 0.0486279 | 1.25868e-06 | 2(Loss) | true |
