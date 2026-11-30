
----
### CitmCatalog Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8568.22 | 0.0405394 | 6947ms | 1151920 | 2560 | 6.91605e+06 | 128213 | 0.00208398 | 0.591563 | 2.81777 | 0.375623 | 0.000914282 | 0.0056182 | 1.38685e-05 | 1(Win) | true |
| simdjson (ondemand) | 8199.89 | 0.101279 | 7243.43ms | 1151920 | 2560 | 4.7131e+07 | 133972 | 0.0308216 | 0.615443 | 3.07995 | 0.347791 | 0.00118669 | 0.00705307 | 1.63392e-05 | 2(Loss) | true |
