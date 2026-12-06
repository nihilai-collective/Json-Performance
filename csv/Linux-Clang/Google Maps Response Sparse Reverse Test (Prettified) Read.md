
----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 3332.41 | 0.0489005 | 1450.46ms | 25388 | 1280 | 16157.7 | 7265.58 | 0.132628 | 1.55132 | 7.33153 | 1.14042 | 0.00345627 | 6.49298e-06 | 1.10781e-06 | 1(Win) | true |
| Jsonifier (generic) | 3279.99 | 0.0519859 | 1463.97ms | 25388 | 2560 | 37698.4 | 7381.69 | 0.133255 | 1.5732 | 7.16705 | 1.2808 | 0.00394173 | 8.64705e-06 | 1.72326e-06 | 2(Loss) | true |
