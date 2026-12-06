
----
### Apache Builds Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1543.06 | 0.0495354 | 886.273ms | 2632 | 640 | 415.544 | 1626.68 | 0.12859 | 3.42339 | 14.3963 | 2.77584 | 0.00426779 | 7.71752e-05 | 8.31117e-06 | 1(Win) | true |
| simdjson (ondemand) | 818.102 | 0.0418324 | 1031.46ms | 2632 | 4890 | 8055.45 | 3068.16 | 0.0592636 | 6.36293 | 29.1657 | 5.50684 | 0.00748558 | 5.71851e-05 | 6.91505e-06 | 2(Loss) | true |
