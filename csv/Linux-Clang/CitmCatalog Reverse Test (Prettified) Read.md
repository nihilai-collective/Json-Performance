
----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1415.48 | 0.0370352 | 10007.3ms | 1151920 | 640 | 5.28744e+07 | 776101 | 0.0215269 | 3.5753 | 16.4666 | 3.34029 | 0.0108316 | 0.0376168 | 7.96849e-05 | 1(Win) | true |
| simdjson (ondemand) | 918.226 | 0.113147 | 7584.12ms | 1151920 | 80 | 1.46596e+08 | 1.19639e+06 | 0.00776756 | 5.52069 | 29.1315 | 5.70678 | 0.014566 | 0.0718797 | 0.000256409 | 2(Loss) | true |
