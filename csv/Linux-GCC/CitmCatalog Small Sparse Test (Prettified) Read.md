
----
### CitmCatalog Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6974.1 | 0.072143 | 793.18ms | 5839 | 4890 | 1622.55 | 798.455 | 0.116614 | 0.77321 | 3.23103 | 0.420106 | 0.000510004 | 2.92091e-05 | 9.63131e-06 | 1(Win) | true |
| simdjson (ondemand) | 6703.49 | 0.10547 | 801.736ms | 5839 | 80 | 61.4074 | 830.688 | 0.097715 | 0.813444 | 3.63778 | 0.401781 | 0.00057801 | 2.14078e-06 | 0 | 2(Loss) | true |
