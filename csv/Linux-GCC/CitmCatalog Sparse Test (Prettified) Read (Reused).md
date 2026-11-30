
----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9200.26 | 0.0393101 | 6555.11ms | 1151920 | 2560 | 5.64018e+06 | 119405 | 0.0937647 | 0.551104 | 2.85025 | 0.35563 | 0.00067876 | 0.00501084 | 8.1925e-06 | 1(Win) | true |
| simdjson (ondemand) | 8344.76 | 0.121324 | 7148.43ms | 1151920 | 320 | 8.16322e+06 | 131646 | 0.106488 | 0.605615 | 3.20156 | 0.345933 | 0.00102495 | 0.0073711 | 1.01108e-05 | 2(Loss) | true |
