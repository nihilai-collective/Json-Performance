
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15176 | 0.0263355 | 8031.83ms | 1151920 | 4890 | 1.77714e+06 | 72387.7 | 0.0556786 | 0.337695 | 1.80099 | 0.0980694 | 0.000153838 | 0.00257214 | 3.13409e-06 | 1(Win) | true |
| simdjson (stage-1) | 14108.6 | 0.0236225 | 8538.44ms | 1151920 | 4890 | 1.65439e+06 | 77864.2 | 0.0154544 | 0.363554 | 1.9361 | 0.073131 | 0.000346125 | 0.00430762 | 2.28409e-06 | 2(Loss) | true |
