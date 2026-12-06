
----
### Github Events Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6606.46 | 0.0324317 | 1662.44ms | 65103 | 2560 | 23781.9 | 9397.94 | 0.0119984 | 0.778112 | 3.81259 | 0.585872 | 0.00137494 | 3.78007e-06 | 1.24802e-06 | 1(Win) | true |
| simdjson (ondemand) | 4789.77 | 0.0772578 | 2021.9ms | 65103 | 320 | 32092.8 | 12962.4 | 0.02856 | 1.07251 | 5.0635 | 0.796323 | 0.00190847 | 2.54405e-06 | 1.92003e-07 | 2(Loss) | true |
