
----
### Marine IK Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9861.15 | 0.115088 | 9135.82ms | 7351818 | 160 | 1.07131e+08 | 710996 | 0.317934 | 0.5184 | 2.24554 | 0.257068 | 0.00250106 | 0.0423699 | 0.000170291 | 1(Win) | true |
| simdjson (ondemand) | 9344.26 | 0.13697 | 9583.17ms | 7351818 | 160 | 1.68994e+08 | 750326 | 0.0439661 | 0.544343 | 2.6464 | 0.256631 | 0.0012174 | 0.0424057 | 0.000232553 | 2(Loss) | true |
