
----
### CitmCatalog Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2876.17 | 0.123146 | 8875.29ms | 500299 | 320 | 1.33544e+07 | 165888 | 0.0984954 | 1.76903 | 10.1273 | 1.73001 | 0.00254329 | 0.000501194 | 6.55233e-06 | 1(Win) | true |
| Jsonifier (generic) | 2840.48 | 0.0562499 | 8955.04ms | 500299 | 1280 | 1.14269e+07 | 167972 | 0.0112538 | 1.79559 | 9.83316 | 1.82049 | 0.00202943 | 0.000698771 | 2.41574e-06 | 2(Loss) | true |
