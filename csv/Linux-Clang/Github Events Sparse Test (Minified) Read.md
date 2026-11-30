
----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8093.05 | 0.0446256 | 1355.52ms | 53331 | 2560 | 20134.6 | 6284.46 | 0.0503035 | 0.637239 | 2.88277 | 0.41715 | 0.000677432 | 4.72433e-06 | 1.69197e-06 | 1(Win) | true |
| simdjson (ondemand) | 6712.92 | 0.0430803 | 1483.95ms | 53331 | 4890 | 52095.9 | 7576.5 | 0.105575 | 0.764342 | 3.3492 | 0.416025 | 0.00103639 | 9.37158e-06 | 4.38286e-06 | 2(Loss) | true |
