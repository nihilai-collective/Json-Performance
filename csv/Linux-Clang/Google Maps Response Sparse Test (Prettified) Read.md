
----
### Google Maps Response Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4225.12 | 0.0604637 | 1300.81ms | 25388 | 640 | 7683.32 | 5730.46 | 0.0185993 | 1.20452 | 5.673 | 0.930794 | 0.00195208 | 5.72367e-06 | 6.15448e-08 | 1(Win) | true |
| simdjson (ondemand) | 4035.03 | 0.130376 | 1336.65ms | 25388 | 640 | 39168.5 | 6000.43 | 0.0269179 | 1.27574 | 5.97192 | 0.887191 | 0.00166116 | 1.05857e-05 | 4.18505e-06 | 2(Loss) | true |
