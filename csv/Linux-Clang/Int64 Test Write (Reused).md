
----
### Int64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2165.53 | 0.414291 | 790.951ms | 1313 | 160 | 918.191 | 578.231 | 0.0854627 | 2.54416 | 11.9337 | 1.31912 | 0.00143279 | 0.000119002 | 3.33206e-05 | 1(Win) | true |
| Glaze | 1043.59 | 0.459793 | 862.578ms | 1313 | 30 | 913.085 | 1199.87 | 0.0860466 | 5.0148 | 21.3481 | 2.74334 | 0.00456969 | 0.00114242 | 0.000507743 | 2(Loss) | true |
