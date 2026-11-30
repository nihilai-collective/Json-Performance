
----
### Apache Builds Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2774.4 | 0.0822565 | 3995.35ms | 94653 | 1280 | 916814 | 32536.1 | 0.0756616 | 1.82267 | 8.83715 | 1.64011 | 0.0039983 | 1.52201e-05 | 9.78079e-06 | 1(Win) | true |
| simdjson (ondemand) | 1822.92 | 0.0811184 | 5555.37ms | 94653 | 320 | 516325 | 49518.5 | 0.00751557 | 2.77452 | 10.6381 | 1.96853 | 0.0105337 | 2.31107e-05 | 1.41966e-05 | 2(Loss) | true |
