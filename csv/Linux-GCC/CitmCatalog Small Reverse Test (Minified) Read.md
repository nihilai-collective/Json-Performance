
----
### CitmCatalog Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 749.505 | 0.0624436 | 1370.88ms | 5092 | 640 | 10475.7 | 6479.09 | 0.0134827 | 6.91009 | 30.3549 | 6.20974 | 0.0059726 | 2.24003e-05 | 4.90966e-06 | 1(Win) | true |
| simdjson (ondemand) | 455.938 | 0.0386861 | 1798.78ms | 5092 | 640 | 10865.7 | 10650.8 | 0.0978288 | 11.3381 | 53.7223 | 10.9633 | 0.0148395 | 4.26527e-05 | 1.56495e-05 | 2(Loss) | true |
