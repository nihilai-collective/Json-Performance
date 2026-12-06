
----
### Random Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3031.98 | 0.0325932 | 6029.93ms | 728486 | 1280 | 7.13927e+06 | 229137 | 0.0862828 | 1.67302 | 8.29945 | 1.41888 | 0.00407914 | 0.00540076 | 5.86405e-06 | 1(Win) | true |
| simdjson (ondemand) | 2685.91 | 0.142116 | 6780.07ms | 728486 | 320 | 4.32407e+07 | 258660 | 0.200396 | 1.866 | 8.50852 | 1.35266 | 0.00456689 | 0.0143491 | 1.11275e-05 | 2(Loss) | true |
