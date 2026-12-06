
----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7280.81 | 0.0793316 | 8994.65ms | 631514 | 40 | 172250 | 82718.7 | 0.124078 | 0.694346 | 3.68648 | 0.549019 | 0.00081364 | 5.3443e-06 | 4.79008e-06 | 1(Win) | true |
| simdjson (ondemand) | 5593.23 | 0.0543178 | 5901.46ms | 631514 | 640 | 2.1893e+06 | 107676 | 0.0230344 | 0.905598 | 4.65202 | 0.647739 | 0.00153305 | 4.89647e-06 | 3.454e-06 | 2(Loss) | true |
