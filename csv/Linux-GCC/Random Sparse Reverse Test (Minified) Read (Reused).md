
----
### Random Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2102.87 | 0.0562981 | 6503ms | 461466 | 1280 | 1.77686e+07 | 209280 | 0.14878 | 2.40904 | 12.5968 | 2.2714 | 0.00413231 | 0.000648214 | 1.53197e-05 | 1(Win) | true |
| simdjson (ondemand) | 1571.35 | 0.0822753 | 8405.31ms | 461466 | 640 | 3.39822e+07 | 280070 | 0.126973 | 3.20344 | 14.0828 | 2.39015 | 0.00930506 | 0.0035305 | 6.41976e-06 | 2(Loss) | true |
