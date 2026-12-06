
----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3117.73 | 0.0281049 | 8210.88ms | 500299 | 1280 | 2.36787e+06 | 153035 | 0.0564762 | 1.63826 | 9.37908 | 1.80098 | 0.00204844 | 7.50333e-06 | 6.4196e-06 | 1(Win) | true |
| simdjson (ondemand) | 2876.32 | 0.0578451 | 8880.63ms | 500299 | 320 | 2.94623e+06 | 165879 | 0.0318071 | 1.76867 | 10.1652 | 1.7271 | 0.00231909 | 9.96279e-06 | 2.77334e-06 | 2(Loss) | true |
