
----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12690.3 | 0.0712882 | 799.362ms | 11579 | 4890 | 1881.67 | 870.162 | 0.0791398 | 0.424081 | 2.09111 | 0.225754 | 0.00017285 | 1.18153e-05 | 5.0511e-06 | 1(Win) | true |
| simdjson (ondemand) | 10506.3 | 0.0838677 | 819.781ms | 11579 | 4890 | 3799.63 | 1051.05 | 0.194637 | 0.50676 | 2.36894 | 0.23154 | 0.000174016 | 6.90553e-06 | 7.94754e-07 | 2(Loss) | true |
