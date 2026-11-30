
----
### Random Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1996.18 | 0.0343254 | 5178.97ms | 409725 | 320 | 1.44467e+06 | 195746 | 0.0457162 | 2.53249 | 12.1651 | 2.33288 | 0.00926473 | 0.00092437 | 3.77921e-05 | 1(Win) | true |
| simdjson (ondemand) | 1445.86 | 0.114237 | 7045.45ms | 409725 | 30 | 2.85938e+06 | 270251 | 0.0958681 | 3.49056 | 14.7119 | 2.66699 | 0.011534 | 0.00196335 | 4.02709e-05 | 2(Loss) | true |
