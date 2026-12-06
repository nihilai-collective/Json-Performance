
----
### Instruments Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3309.99 | 0.155794 | 847.385ms | 4669 | 30 | 131.771 | 1345.23 | 0.1837 | 1.60424 | 7.40972 | 1.32041 | 0.00134219 | 5.71143e-05 | 7.13929e-06 | 1(Win) | true |
| simdjson (ondemand) | 2505.13 | 0.127689 | 891.114ms | 4669 | 1280 | 6593.31 | 1777.44 | 0.0947221 | 2.1015 | 9.78111 | 1.52474 | 0.00218529 | 1.7904e-05 | 1.67327e-07 | 2(Loss) | true |
