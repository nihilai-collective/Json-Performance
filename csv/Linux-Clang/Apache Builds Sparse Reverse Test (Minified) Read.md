
----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1820.12 | 0.0378658 | 5724.08ms | 94653 | 1280 | 451413 | 49594.7 | 0.0386783 | 2.79122 | 12.7463 | 2.49762 | 0.00668546 | 1.6194e-05 | 9.88809e-06 | 1(Win) | true |
| simdjson (ondemand) | 1555.57 | 0.0417415 | 6512.48ms | 94653 | 640 | 375498 | 58029.1 | 0.0200236 | 3.25287 | 13.672 | 2.45949 | 0.010325 | 5.03484e-06 | 1.70029e-06 | 2(Loss) | true |
