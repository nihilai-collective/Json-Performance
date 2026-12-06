
----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9957.92 | 0.113005 | 9081.42ms | 7351818 | 160 | 1.01291e+08 | 704087 | 0.114829 | 0.510644 | 2.24559 | 0.25708 | 0.00249191 | 0.0423757 | 1.43527e-05 | 1(Win) | true |
| simdjson (ondemand) | 9381.03 | 0.0802871 | 9599.3ms | 7351818 | 320 | 1.15221e+08 | 747385 | 0.0290566 | 0.539722 | 2.64645 | 0.256643 | 0.00121844 | 0.0424188 | 0.000153097 | 2(Loss) | true |
