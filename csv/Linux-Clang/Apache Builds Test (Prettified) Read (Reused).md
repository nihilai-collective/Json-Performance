
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2555.95 | 0.0207488 | 6619.85ms | 124597 | 2560 | 238197 | 46489.5 | 0.0395674 | 1.98062 | 9.19633 | 1.58622 | 0.00420334 | 7.20448e-06 | 4.29823e-06 | 1(Win) | true |
| simdjson (ondemand) | 2104.51 | 0.0424895 | 7590.73ms | 124597 | 640 | 368348 | 56462.1 | 0.0291182 | 2.41045 | 10.0225 | 1.71341 | 0.0073738 | 1.1487e-05 | 8.00079e-06 | 2(Loss) | true |
