
----
### Random Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3555.58 | 0.074457 | 965.544ms | 8051 | 320 | 827.255 | 2159.43 | 0.175702 | 1.47637 | 6.18457 | 0.974289 | 0.0012087 | 1.24208e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 3020.79 | 0.0738095 | 1007.64ms | 8051 | 640 | 2252.5 | 2541.73 | 0.0468825 | 1.7285 | 6.45671 | 0.86039 | 0.00144392 | 2.34831e-05 | 3.49335e-06 | 2(Loss) | true |
