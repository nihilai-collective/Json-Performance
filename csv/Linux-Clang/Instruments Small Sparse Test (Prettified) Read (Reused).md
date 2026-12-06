
----
### Instruments Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6895.5 | 0.0770343 | 819.921ms | 7932 | 1280 | 914.139 | 1097.03 | 0.103868 | 0.768622 | 3.41503 | 0.449067 | 0.000506749 | 1.5759e-05 | 3.93974e-07 | 1(Win) | true |
| simdjson (ondemand) | 6653.24 | 0.0712876 | 825.655ms | 7932 | 320 | 210.222 | 1136.97 | 0.00412296 | 0.80189 | 3.65129 | 0.395739 | 0.000813556 | 1.37891e-05 | 1.5759e-06 | 2(Loss) | true |
