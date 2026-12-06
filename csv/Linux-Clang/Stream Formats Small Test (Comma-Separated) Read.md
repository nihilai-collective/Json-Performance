
----
### Stream Formats Small Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Stream%20Formats%20Small%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3529.72 | 0.12051 | 6537.22ms | 16002591 | 30 | 8.14459e+08 | 4.32364e+06 | 0.103467 | 1.43554 | 7.86687 | 1.31417 | 0.000806205 | 0.0366385 | 0.00660623 | 1(Win) | true |
| simdjson (ondemand) | 1961.78 | 0.136705 | 5477.96ms | 16002591 | 30 | 3.3929e+09 | 7.7793e+06 | 0.212534 | 2.59391 | 12.65 | 2.08617 | 0.00140543 | 0.0543007 | 0.00782439 | 2(Loss) | true |
