
----
### Discord Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2761.78 | 0.0184292 | 3650.09ms | 83958 | 2560 | 73080.4 | 28991.7 | 0.00795693 | 1.83015 | 9.22935 | 1.69497 | 0.0022515 | 9.72864e-06 | 5.3133e-06 | 1(Win) | true |
| simdjson (ondemand) | 1992.85 | 0.11874 | 4746.2ms | 83958 | 30 | 68278.7 | 40177.9 | 0.219757 | 2.5383 | 11.4895 | 1.98886 | 0.00639288 | 8.89334e-05 | 6.74941e-05 | 2(Loss) | true |
