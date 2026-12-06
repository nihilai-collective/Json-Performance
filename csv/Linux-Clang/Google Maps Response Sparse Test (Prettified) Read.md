
----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4138.47 | 0.0269918 | 1307.78ms | 25388 | 4890 | 12194.1 | 5850.44 | 0.104239 | 1.24561 | 5.65736 | 0.929691 | 0.00180345 | 1.08903e-05 | 2.77896e-06 | 1(Win) | true |
| simdjson (ondemand) | 3943.13 | 0.0249219 | 1335.7ms | 25388 | 4890 | 11451 | 6140.27 | 0.151257 | 1.29882 | 5.97365 | 0.886718 | 0.00142344 | 1.00042e-05 | 2.52925e-06 | 2(Loss) | true |
