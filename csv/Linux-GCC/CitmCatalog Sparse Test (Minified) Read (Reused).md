
----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5457.64 | 0.0746686 | 9446.01ms | 500299 | 640 | 2.72714e+06 | 87422.9 | 0.00741849 | 0.928389 | 4.93347 | 0.762054 | 0.000926896 | 7.03017e-06 | 5.1438e-06 | 1(Win) | true |
| simdjson (ondemand) | 4992.69 | 0.0396195 | 5308.03ms | 500299 | 1280 | 1.83493e+06 | 95564.2 | 0.0333624 | 1.01253 | 5.61391 | 0.720435 | 0.00111032 | 2.22351e-05 | 1.79549e-05 | 2(Loss) | true |
