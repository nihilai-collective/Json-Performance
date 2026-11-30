
----
### CitmCatalog Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5335.19 | 0.0926805 | 805.776ms | 5092 | 2560 | 1821.77 | 910.204 | 0.0141214 | 1.00138 | 4.58229 | 0.691084 | 0.0013767 | 2.40113e-05 | 7.13435e-06 | 1(Win) | true |
| simdjson (ondemand) | 4581.02 | 0.0438552 | 824.881ms | 5092 | 4890 | 1056.83 | 1060.05 | 0.0960949 | 1.15567 | 5.39022 | 0.6685 | 0.00100125 | 2.43776e-05 | 5.5422e-06 | 2(Loss) | true |
