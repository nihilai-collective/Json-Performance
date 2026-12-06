
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2113.19 | 0.0520055 | 981.16ms | 5839 | 2560 | 4807.7 | 2635.11 | 0.196828 | 2.45694 | 9.73369 | 1.73831 | 0.000857582 | 8.81064e-05 | 3.34496e-05 | 1(Win) | true |
| simdjson (ondemand) | 1907.51 | 0.0932355 | 1009.61ms | 5839 | 80 | 592.646 | 2919.25 | 0.0917172 | 2.73798 | 10.4218 | 1.77822 | 0.00159488 | 2.14078e-05 | 0 | 2(Loss) | true |
