
----
### Random Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2480.76 | 0.0372446 | 7339.9ms | 728486 | 640 | 6.96273e+06 | 280051 | 0.0776646 | 2.04122 | 10.004 | 1.80225 | 0.00512199 | 0.0057499 | 6.95149e-06 | 1(Win) | true |
| simdjson (ondemand) | 2031.39 | 0.104841 | 8918.03ms | 728486 | 320 | 4.11405e+07 | 342001 | 0.0885503 | 2.48862 | 10.8136 | 1.84156 | 0.00772498 | 0.0141492 | 5.16654e-05 | 2(Loss) | true |
