
----
### CitmCatalog Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5972.65 | 0.0303593 | 9806.84ms | 1151920 | 1280 | 3.9912e+06 | 183931 | 0.0449856 | 0.854925 | 4.8001 | 0.812962 | 0.00103079 | 0.00821963 | 2.447e-06 | 1(Win) | true |
| simdjson (ondemand) | 5379.12 | 0.0400658 | 5392.02ms | 1151920 | 160 | 1.07125e+06 | 204226 | 0.0379258 | 0.939089 | 5.18969 | 0.785977 | 0.00166329 | 0.0110424 | 1.74708e-06 | 2(Loss) | true |
