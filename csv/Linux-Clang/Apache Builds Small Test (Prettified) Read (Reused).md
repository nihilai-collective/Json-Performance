
----
### Apache Builds Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2852.57 | 0.101377 | 837.494ms | 3370 | 2560 | 3339.68 | 1126.66 | 0.147688 | 1.86993 | 7.42878 | 1.23264 | 0.000600658 | 3.18759e-05 | 8.22978e-06 | 1(Win) | true |
| simdjson (ondemand) | 2366.07 | 0.0622714 | 865.149ms | 3370 | 4890 | 3498.58 | 1358.32 | 0.383948 | 2.23809 | 8.40208 | 1.3546 | 0.00155189 | 6.54761e-05 | 3.25257e-05 | 2(Loss) | true |
