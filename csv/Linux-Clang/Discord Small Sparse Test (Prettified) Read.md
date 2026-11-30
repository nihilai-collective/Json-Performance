
----
### Discord Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5077.07 | 0.0710218 | 842.777ms | 6701 | 4890 | 3907.91 | 1258.71 | 0.184485 | 1.04345 | 4.40636 | 0.658111 | 0.000280519 | 2.8412e-05 | 1.32752e-05 | 1(Win) | true |
| simdjson (ondemand) | 4713.65 | 0.0483136 | 850.58ms | 6701 | 4890 | 2098.03 | 1355.76 | 0.0492401 | 1.12449 | 4.73929 | 0.619311 | 0.00027472 | 2.92054e-05 | 1.7212e-05 | 2(Loss) | true |
