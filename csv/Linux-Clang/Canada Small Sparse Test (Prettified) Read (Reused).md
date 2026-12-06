
----
### Canada Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 11849.9 | 0.104064 | 802.872ms | 11579 | 1280 | 1203.73 | 931.875 | 0.0849379 | 0.455109 | 2.07747 | 0.222213 | 0.000174683 | 1.59907e-05 | 4.85793e-06 | 1(Win) | true |
| simdjson (ondemand) | 11176.5 | 0.10158 | 809.872ms | 11579 | 1280 | 1289.32 | 988.02 | 0.131482 | 0.480724 | 2.35435 | 0.228344 | 0.000194992 | 8.97368e-06 | 4.04828e-07 | 2(Loss) | true |
