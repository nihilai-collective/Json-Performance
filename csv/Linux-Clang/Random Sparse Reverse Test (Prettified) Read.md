
----
### Random Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2702.2 | 0.0415977 | 6291.39ms | 676745 | 640 | 6.31733e+06 | 238840 | 0.0330218 | 1.8689 | 8.31846 | 1.50238 | 0.00821831 | 0.00242165 | 7.7785e-06 | 1(Win) | true |
| simdjson (ondemand) | 2329.39 | 0.0393741 | 7339.08ms | 676745 | 640 | 7.6167e+06 | 277066 | 0.229276 | 2.17066 | 9.71693 | 1.59402 | 0.00636925 | 0.00851491 | 7.71155e-06 | 2(Loss) | true |
