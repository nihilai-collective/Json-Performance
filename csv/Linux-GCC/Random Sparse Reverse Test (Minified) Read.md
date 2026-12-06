
----
### Random Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1744.32 | 0.0962578 | 6594.92ms | 461466 | 30 | 1.76937e+06 | 252297 | 0.052664 | 2.89986 | 14.7869 | 2.77286 | 0.00495313 | 0.000898947 | 8.52356e-06 | 1(Win) | true |
| simdjson (ondemand) | 1357.03 | 0.0689341 | 8474.11ms | 461466 | 1280 | 6.39705e+07 | 324303 | 0.166916 | 3.72273 | 16.2718 | 2.89053 | 0.0105806 | 0.0061649 | 1.37994e-05 | 2(Loss) | true |
