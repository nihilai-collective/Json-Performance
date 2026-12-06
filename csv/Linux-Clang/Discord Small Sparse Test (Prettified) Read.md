
----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5027.45 | 0.0978156 | 841.842ms | 6701 | 640 | 989.42 | 1271.14 | 0.191509 | 1.03983 | 4.43098 | 0.658857 | 0.000169518 | 2.56492e-05 | 2.09857e-06 | 1(Win) | true |
| simdjson (ondemand) | 4766.86 | 0.0899922 | 849.569ms | 6701 | 1280 | 1863.09 | 1340.63 | 0.00611925 | 1.11096 | 4.74064 | 0.619162 | 0.000217785 | 1.77212e-05 | 3.38103e-06 | 2(Loss) | true |
