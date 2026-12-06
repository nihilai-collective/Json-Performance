
----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6864.09 | 0.0313866 | 9482.06ms | 631514 | 4890 | 3.7085e+06 | 87740.5 | 0.126578 | 0.734688 | 3.70966 | 0.56233 | 0.000897457 | 7.31161e-06 | 3.91276e-06 | 1(Win) | true |
| simdjson (ondemand) | 5572.82 | 0.109562 | 5901.94ms | 631514 | 320 | 4.48623e+06 | 108071 | 0.0225569 | 0.913395 | 4.58389 | 0.640718 | 0.00137823 | 1.42366e-05 | 3.33524e-06 | 2(Loss) | true |
