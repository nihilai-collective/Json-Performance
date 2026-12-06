
----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3180.53 | 0.111157 | 762.234ms | 1691 | 4890 | 1553.35 | 507.043 | 0.355635 | 1.74763 | 6.60024 | 1.16972 | 0.00214403 | 5.72017e-05 | 1.88657e-05 | 1(Win) | true |
| simdjson (ondemand) | 2524.95 | 0.0676581 | 774.614ms | 1691 | 4890 | 913.122 | 638.69 | 0.157483 | 2.17314 | 8.49793 | 1.4589 | 0.000633451 | 5.80482e-05 | 1.94703e-05 | 2(Loss) | true |
