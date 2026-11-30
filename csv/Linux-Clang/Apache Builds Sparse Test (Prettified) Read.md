
----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2939.8 | 0.0478549 | 4771.86ms | 124597 | 320 | 119725 | 40419.4 | 0.0394613 | 1.71998 | 7.51777 | 1.34766 | 0.00429161 | 2.08673e-05 | 1.58511e-05 | 1(Win) | true |
| simdjson (ondemand) | 2390.04 | 0.0476412 | 5717.64ms | 124597 | 640 | 359047 | 49716.8 | 0.00557816 | 2.11584 | 8.32656 | 1.43017 | 0.0076878 | 7.71236e-06 | 4.97855e-06 | 2(Loss) | true |
