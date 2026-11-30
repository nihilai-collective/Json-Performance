
----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3563.71 | 0.0368871 | 1407.15ms | 25388 | 2560 | 16078.4 | 6794.01 | 0.134098 | 1.43399 | 6.90121 | 1.20738 | 0.0034452 | 2.68028e-05 | 1.34475e-05 | 1(Win) | true |
| simdjson (ondemand) | 3327.86 | 0.0886319 | 1456.74ms | 25388 | 1280 | 53225.3 | 7275.52 | 0.0741021 | 1.53825 | 7.09607 | 1.14444 | 0.00311752 | 1.08011e-05 | 3.04647e-06 | 2(Loss) | true |
