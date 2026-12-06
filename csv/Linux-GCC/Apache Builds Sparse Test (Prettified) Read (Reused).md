
----
### Apache Builds Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4042.56 | 0.0472983 | 4157.38ms | 124597 | 1280 | 247403 | 29393.5 | 0.0540112 | 1.24589 | 6.21876 | 0.947863 | 0.00247655 | 2.66484e-06 | 5.58049e-07 | 1(Win) | true |
| simdjson (ondemand) | 2920.55 | 0.0351439 | 5301.38ms | 124597 | 1280 | 261695 | 40685.8 | 0.27131 | 1.74302 | 6.79734 | 1.14339 | 0.00537256 | 3.05987e-06 | 8.7783e-07 | 2(Loss) | true |
