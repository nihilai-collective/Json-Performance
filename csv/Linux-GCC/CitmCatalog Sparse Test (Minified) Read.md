
----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5408.75 | 0.0167263 | 9540.82ms | 500299 | 4890 | 1.06457e+06 | 88213.1 | 0.00823635 | 0.941803 | 4.97259 | 0.768361 | 0.000968863 | 5.17441e-06 | 3.32603e-06 | 1(Win) | true |
| simdjson (ondemand) | 4976.75 | 0.0545965 | 5253.98ms | 500299 | 80 | 219173 | 95870.2 | 0.0382793 | 1.01557 | 5.63967 | 0.727071 | 0.00114512 | 3.49791e-06 | 2.52349e-06 | 2(Loss) | true |
