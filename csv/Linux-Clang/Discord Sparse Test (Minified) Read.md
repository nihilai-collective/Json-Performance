
----
### Discord Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2323.45 | 0.0315381 | 3050.94ms | 56369 | 2560 | 136309 | 23137 | 0.0322617 | 2.18002 | 9.98389 | 1.77002 | 0.00339218 | 1.76086e-05 | 9.93038e-06 | 1(Win) | true |
| simdjson (ondemand) | 2138.83 | 0.0232715 | 3257.47ms | 56369 | 4890 | 167297 | 25134.2 | 0.113435 | 2.362 | 10.4363 | 1.7018 | 0.00419505 | 3.14608e-05 | 2.00657e-05 | 2(Loss) | true |
