
----
### Marine IK Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7092.11 | 0.200624 | 6312.63ms | 7351818 | 30 | 1.18012e+08 | 988597 | 0.233084 | 0.721312 | 2.87138 | 0.436874 | 0.00248598 | 0.0635554 | 0.000357218 | 1(Win) | true |
| simdjson (ondemand) | 6243.17 | 0.0356355 | 7135.86ms | 7351818 | 160 | 2.5625e+07 | 1.12303e+06 | 0.0326234 | 0.808711 | 4.06888 | 0.60648 | 0.000976961 | 0.0847687 | 6.60126e-06 | 2(Loss) | true |
