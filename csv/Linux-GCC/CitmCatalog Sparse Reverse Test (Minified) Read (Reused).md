
----
### CitmCatalog Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3058.5 | 0.0671663 | 8342.53ms | 500299 | 640 | 7.02628e+06 | 155999 | 0.193417 | 1.65617 | 9.37127 | 1.80146 | 0.00190437 | 7.48209e-05 | 6.59824e-05 | 1(Win) | true |
| simdjson (ondemand) | 2834.49 | 0.0805173 | 9049.93ms | 500299 | 80 | 1.46953e+06 | 168328 | 0.0283518 | 1.78277 | 10.1651 | 1.72679 | 0.00240888 | 8.99462e-06 | 7.09576e-06 | 2(Loss) | true |
