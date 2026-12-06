
----
### Twitter Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9732.46 | 0.0244182 | 6922.84ms | 631514 | 4890 | 1.1165e+06 | 61881.5 | 0.0758009 | 0.520039 | 2.65109 | 0.307862 | 0.000640043 | 2.12363e-06 | 9.59489e-07 | 1(Win) | true |
| simdjson (ondemand) | 8373.27 | 0.0255172 | 7928.97ms | 631514 | 4890 | 1.64722e+06 | 71926.3 | 0.0912804 | 0.603088 | 3.05493 | 0.29683 | 0.000700484 | 6.70217e-06 | 4.10997e-06 | 2(Loss) | true |
