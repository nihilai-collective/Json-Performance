
----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5592.92 | 0.0743669 | 5214.75ms | 1151920 | 160 | 3.41387e+06 | 196419 | 0.090947 | 0.915752 | 4.83834 | 0.828675 | 0.00119135 | 0.00908878 | 1.45735e-05 | 1(Win) | true |
| simdjson (ondemand) | 5455.33 | 0.0653567 | 5299.14ms | 1151920 | 80 | 1.38571e+06 | 201373 | 0.0237935 | 0.927522 | 5.08053 | 0.783645 | 0.00175364 | 0.0104637 | 5.55594e-06 | 2(Loss) | true |
