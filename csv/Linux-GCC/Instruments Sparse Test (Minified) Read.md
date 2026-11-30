
----
### Instruments Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5283.89 | 0.0928832 | 2678.7ms | 108313 | 160 | 52753.1 | 19549.1 | 0.0482031 | 0.957514 | 5.24029 | 0.807115 | 0.000895553 | 1.17714e-05 | 9.63642e-06 | 1(Win) | true |
| simdjson (ondemand) | 4562.71 | 0.0417268 | 2995.33ms | 108313 | 320 | 28555.9 | 22639 | 0.00154603 | 1.10938 | 5.90201 | 0.769409 | 0.001065 | 3.80841e-06 | 2.04846e-06 | 2(Loss) | true |
