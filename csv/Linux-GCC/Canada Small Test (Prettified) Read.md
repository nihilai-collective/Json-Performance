
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1883.67 | 0.106974 | 1312.98ms | 11579 | 160 | 6292.34 | 5862.29 | 0.0232364 | 2.75309 | 12.323 | 2.33768 | 0.00130031 | 3.77839e-05 | 2.32101e-05 | 1(Win) | true |
| simdjson (ondemand) | 1791.6 | 0.107734 | 1343.91ms | 11579 | 40 | 1763.69 | 6163.52 | 0.011491 | 2.89528 | 13.477 | 2.33328 | 0.00176397 | 4.31816e-05 | 2.80681e-05 | 2(Loss) | true |
