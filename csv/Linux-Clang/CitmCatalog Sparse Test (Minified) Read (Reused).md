
----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5367.4 | 0.0471601 | 9703.66ms | 500299 | 640 | 1.12476e+06 | 88892.7 | 0.0878004 | 0.946824 | 4.92123 | 0.781097 | 0.000908304 | 1.11808e-05 | 9.01024e-06 | 1(Win) | true |
| simdjson (ondemand) | 4882.16 | 0.0711844 | 5373.49ms | 500299 | 160 | 774328 | 97727.6 | 0.0872839 | 1.035 | 5.48702 | 0.717761 | 0.00116116 | 4.11254e-05 | 1.75145e-05 | 2(Loss) | true |
