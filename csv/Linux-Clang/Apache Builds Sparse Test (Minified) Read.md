
----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2367.82 | 0.0544392 | 4547.97ms | 94653 | 320 | 137831 | 38122.9 | 0.0078031 | 2.1356 | 9.3637 | 1.75391 | 0.00585702 | 1.62435e-05 | 1.15224e-05 | 1(Win) | true |
| simdjson (ondemand) | 1820.34 | 0.0495941 | 5612.89ms | 94653 | 640 | 387082 | 49588.6 | 0.31006 | 2.78343 | 10.9822 | 1.93989 | 0.0102923 | 8.60049e-06 | 4.58913e-06 | 2(Loss) | true |
