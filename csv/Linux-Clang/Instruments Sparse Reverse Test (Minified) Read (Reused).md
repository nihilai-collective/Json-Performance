
----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3712.61 | 0.0341768 | 3515.13ms | 108313 | 1280 | 115738 | 27822.8 | 0.0326345 | 1.38245 | 7.79729 | 1.40007 | 0.000709763 | 4.52248e-06 | 2.60385e-06 | 1(Win) | true |
| simdjson (ondemand) | 2660.27 | 0.022791 | 4631.96ms | 108313 | 4890 | 382953 | 38828.8 | 0.114194 | 1.91067 | 10.1451 | 1.54294 | 0.0030463 | 5.07504e-06 | 2.53375e-06 | 2(Loss) | true |
