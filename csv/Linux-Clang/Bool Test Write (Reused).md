
----
### Bool Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4450.22 | 0.111675 | 747.493ms | 905 | 4890 | 229.38 | 193.94 | 1.29364 | 1.40203 | 6.01989 | 0.27293 | 0.00221831 | 9.49056e-05 | 1.3332e-05 | 1(Win) | true |
| Glaze | 951.38 | 0.367563 | 826.186ms | 905 | 640 | 7115.95 | 907.183 | 0.258851 | 5.5646 | 24.0597 | 3.14917 | 0.0011654 | 6.56077e-05 | 0 | 2(Loss) | true |
