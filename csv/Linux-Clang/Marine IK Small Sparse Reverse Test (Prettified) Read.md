
----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7558.45 | 0.0398584 | 949.915ms | 18245 | 4890 | 4116.9 | 2302.03 | 0.172633 | 0.688859 | 3.10973 | 0.479255 | 0.000254153 | 1.1668e-05 | 2.49949e-06 | 1(Win) | true |
| simdjson (ondemand) | 5692.45 | 0.0452394 | 1023.89ms | 18245 | 4890 | 9350.47 | 3056.64 | 0.147446 | 0.915862 | 4.27778 | 0.63453 | 0.000446569 | 9.93073e-06 | 4.13593e-06 | 2(Loss) | true |
