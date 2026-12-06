
----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3039.91 | 0.0197669 | 8386.79ms | 500299 | 2560 | 2.46408e+06 | 156953 | 0.0540406 | 1.67693 | 9.55702 | 1.81175 | 0.00202234 | 1.46967e-05 | 1.24387e-05 | 1(Win) | true |
| simdjson (ondemand) | 2904.98 | 0.0257991 | 8745.12ms | 500299 | 640 | 1.14911e+06 | 164243 | 0.0997707 | 1.73974 | 10.0934 | 1.72142 | 0.00203812 | 5.1285e-05 | 1.0375e-05 | 2(Loss) | true |
