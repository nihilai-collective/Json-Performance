
----
### Discord Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3835.98 | 0.101864 | 879.305ms | 6701 | 1280 | 3686.18 | 1665.96 | 0.224777 | 1.37469 | 5.80107 | 0.985823 | 0.000762596 | 2.23847e-05 | 8.1611e-07 | 1(Win) | true |
| simdjson (ondemand) | 2908.06 | 0.213308 | 935.094ms | 6701 | 320 | 7031.34 | 2197.54 | 0.0886719 | 1.79126 | 8.03164 | 1.19997 | 0.00132676 | 3.45098e-05 | 7.46157e-06 | 2(Loss) | true |
