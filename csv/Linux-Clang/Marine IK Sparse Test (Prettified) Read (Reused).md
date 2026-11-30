
----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 9739.31 | 0.470439 | 9236.03ms | 7351818 | 40 | 4.58775e+08 | 719891 | 0.113825 | 0.523328 | 2.49475 | 0.256642 | 0.000772649 | 0.0424078 | 0.000183784 | 1(Win) | true |
| Jsonifier (generic) | 9439.29 | 0.0965491 | 9562.11ms | 7351818 | 640 | 3.29145e+08 | 742772 | 0.110121 | 0.536115 | 2.25888 | 0.261901 | 0.00248535 | 0.0423727 | 0.000105202 | 2(Loss) | true |
