
----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7420.39 | 0.108367 | 770.696ms | 4630 | 1280 | 532.246 | 595.052 | 0.100468 | 0.739034 | 3.66976 | 0.505011 | 0.000476343 | 1.99109e-05 | 8.43683e-07 | 1(Win) | true |
| simdjson (ondemand) | 6542.31 | 0.0628126 | 778.248ms | 4630 | 2560 | 460.08 | 674.916 | 0.0115768 | 0.829266 | 4.10367 | 0.491793 | 0.000432303 | 1.81392e-05 | 1.09679e-06 | 2(Loss) | true |
