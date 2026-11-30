
----
### Apache Builds Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 11975.3 | 0.262995 | 759.008ms | 3643 | 4890 | 2846.76 | 290.118 | 0.0324627 | 0.482461 | 1.66758 | 0.272303 | 0.000276183 | 3.5814e-05 | 8.13954e-06 | 1(Win) | true |
| Glaze | 3751.85 | 0.160275 | 830.366ms | 3682 | 4890 | 11003.2 | 935.918 | 0.237403 | 1.39184 | 4.19772 | 0.680609 | 0.0002802 | 3.77118e-05 | 1.0386e-05 | 2(Loss) | true |
