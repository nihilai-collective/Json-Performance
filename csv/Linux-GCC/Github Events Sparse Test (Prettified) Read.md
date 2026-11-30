
----
### Github Events Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 9167.25 | 0.0936809 | 1409.38ms | 65103 | 30 | 1207.67 | 6772.7 | 0.0763449 | 0.565818 | 2.66825 | 0.334977 | 0.000552458 | 5.12009e-06 | 1.02402e-06 | 1(Win) | true |
| simdjson (ondemand) | 7722.76 | 0.114368 | 1529.1ms | 65103 | 320 | 27053 | 8039.49 | 0.0346606 | 0.660689 | 3.03915 | 0.354362 | 0.000830895 | 2.97605e-06 | 7.20013e-07 | 2(Loss) | true |
