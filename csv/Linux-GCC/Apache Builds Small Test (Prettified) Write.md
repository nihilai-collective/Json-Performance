
----
### Apache Builds Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 14667.7 | 0.244939 | 26.139ms | 3643 | 160 | 53.8552 | 236.863 | 0.00527704 | 0.149756 | 1(Win) | true |
| Glaze | 4382.58 | 0.109782 | 84.0162ms | 3682 | 40 | 30.9481 | 801.225 | 0.0800216 | 0.546687 | 2(Loss) | true |
| simdjson (reflection) | 571.885 | 0.216724 | 602.987ms | 3643 | 1280 | 221883 | 6075.06 | 0.122277 | 4.31012 | 3(Loss) | true |
