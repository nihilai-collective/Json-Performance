
----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5408.88 | 0.0307866 | 9581.14ms | 500299 | 2560 | 1.88803e+06 | 88211 | 0.0714775 | 0.936401 | 4.95885 | 0.768325 | 0.000964893 | 1.12605e-05 | 8.47384e-06 | 1(Win) | true |
| simdjson (ondemand) | 4926.07 | 0.120634 | 5319.11ms | 500299 | 160 | 2.18433e+06 | 96856.6 | 0.208045 | 1.02534 | 5.63941 | 0.726724 | 0.00115496 | 1.62153e-05 | 8.51991e-06 | 2(Loss) | true |
