
----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2243.55 | 0.0408893 | 4729.59ms | 94653 | 640 | 173219 | 40234.5 | 0.040389 | 2.24894 | 9.53992 | 1.75793 | 0.00709293 | 5.87673e-06 | 2.5752e-06 | 1(Win) | true |
| simdjson (ondemand) | 1770.85 | 0.0783719 | 5830.72ms | 94653 | 4890 | 7.80432e+06 | 50974.5 | 0.228165 | 2.85705 | 11.0233 | 1.95211 | 0.0107235 | 1.34254e-05 | 6.70839e-06 | 2(Loss) | true |
