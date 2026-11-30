
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1423.95 | 0.127875 | 8742ms | 500299 | 80 | 1.46869e+07 | 335070 | 0.0993691 | 3.54766 | 15.882 | 2.96743 | 0.0163949 | 0.0113116 | 0.000305492 | 1(Win) | true |
| simdjson (ondemand) | 1149.14 | 0.0785519 | 5372.32ms | 500299 | 160 | 1.70196e+07 | 415200 | 0.107105 | 4.38945 | 17.6821 | 3.05472 | 0.0228441 | 0.0175914 | 0.000113532 | 2(Loss) | true |
