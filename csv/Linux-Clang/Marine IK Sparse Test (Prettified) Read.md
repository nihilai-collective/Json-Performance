
----
### Marine IK Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 9749.97 | 0.114676 | 9251.37ms | 7351818 | 320 | 2.1761e+08 | 719104 | 0.0424901 | 0.524236 | 2.49451 | 0.256639 | 0.000972161 | 0.0424045 | 8.91425e-05 | 1(Win) | true |
| Jsonifier (generic) | 9452.6 | 0.100468 | 9528.19ms | 7351818 | 640 | 3.55403e+08 | 741726 | 0.448449 | 0.540845 | 2.25903 | 0.261931 | 0.00243236 | 0.0423711 | 0.000137812 | 2(Loss) | true |
