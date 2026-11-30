
----
### Marine IK Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7885.61 | 0.170392 | 5673.17ms | 7351818 | 160 | 3.67228e+08 | 889118 | 0.316857 | 0.649698 | 2.94525 | 0.432025 | 0.00195664 | 0.0635639 | 3.39627e-06 | 1(Win) | true |
| simdjson (ondemand) | 6159.06 | 0.11984 | 7245.98ms | 7351818 | 80 | 1.48886e+08 | 1.13836e+06 | 0.202779 | 0.822941 | 4.22114 | 0.606514 | 0.00106456 | 0.0848005 | 4.12687e-05 | 2(Loss) | true |
