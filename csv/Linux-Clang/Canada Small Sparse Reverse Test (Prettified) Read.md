
----
### Canada Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10040.5 | 0.0640094 | 822.987ms | 11579 | 160 | 79.2931 | 1099.8 | 0.0147776 | 0.52232 | 2.69635 | 0.36048 | 0.000260169 | 1.29545e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 8710.81 | 0.166393 | 840.729ms | 11579 | 2560 | 11390.3 | 1267.69 | 0.00785694 | 0.608573 | 2.96286 | 0.362294 | 0.000268907 | 1.14026e-05 | 4.89167e-06 | 2(Loss) | true |
