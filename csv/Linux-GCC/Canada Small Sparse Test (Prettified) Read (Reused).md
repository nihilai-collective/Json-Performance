
----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 13203.7 | 0.0356182 | 794.925ms | 11579 | 2560 | 227.162 | 836.326 | 0.0177052 | 0.407872 | 2.08135 | 0.220572 | 0.000174616 | 5.83627e-06 | 3.37356e-08 | 1(Win) | true |
| simdjson (ondemand) | 11173.7 | 0.0550999 | 810.845ms | 11579 | 4890 | 1449.96 | 988.263 | 0.038365 | 0.477156 | 2.43778 | 0.229467 | 0.000173009 | 1.26454e-05 | 3.70885e-06 | 2(Loss) | true |
