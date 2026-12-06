
----
### Apache Builds Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3070.4 | 0.0151667 | 4607.25ms | 124597 | 4890 | 168469 | 38700.2 | 0.0490123 | 1.64418 | 7.623 | 1.2764 | 0.00461302 | 4.39207e-06 | 1.67903e-06 | 1(Win) | true |
| simdjson (ondemand) | 2346.83 | 0.0750774 | 5691.48ms | 124597 | 320 | 462404 | 50632.1 | 0.148222 | 2.15573 | 8.1827 | 1.46626 | 0.00823781 | 4.86569e-06 | 1.50485e-06 | 2(Loss) | true |
