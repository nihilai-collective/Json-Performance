
----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7830.74 | 0.0424572 | 766.947ms | 4630 | 640 | 36.6807 | 563.869 | 0.0260409 | 0.704878 | 3.51188 | 0.492873 | 0.000432303 | 6.74946e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6579.94 | 0.040418 | 781.451ms | 4630 | 1280 | 94.1626 | 671.056 | 0.297846 | 0.827632 | 4.11685 | 0.494384 | 0.000432303 | 8.7743e-06 | 8.43683e-07 | 2(Loss) | true |
