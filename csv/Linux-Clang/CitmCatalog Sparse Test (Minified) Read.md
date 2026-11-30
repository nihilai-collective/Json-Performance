
----
### CitmCatalog Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5309.83 | 0.014953 | 9704.56ms | 500299 | 4890 | 882805 | 89856.4 | 0.225598 | 0.957298 | 4.95033 | 0.787915 | 0.000944252 | 1.08185e-05 | 8.40234e-06 | 1(Win) | true |
| simdjson (ondemand) | 4839.88 | 0.0272845 | 5424.87ms | 500299 | 1280 | 926043 | 98581.4 | 0.0149962 | 1.04238 | 5.51607 | 0.724557 | 0.00118409 | 5.03964e-05 | 1.21787e-05 | 2(Loss) | true |
