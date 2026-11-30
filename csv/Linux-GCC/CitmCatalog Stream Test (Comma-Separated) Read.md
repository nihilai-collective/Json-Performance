
----
### CitmCatalog Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1495.3 | 0.0393182 | 9626.18ms | 4525119 | 160 | 2.06019e+08 | 2.88603e+06 | 0.0379783 | 3.37764 | 17.1248 | 3.1921 | 0.0105773 | 0.0773809 | 0.00112089 | 1(Win) | true |
| simdjson (ondemand) | 989.559 | 0.049569 | 6911.29ms | 4525119 | 80 | 3.73841e+08 | 4.36102e+06 | 0.0345029 | 5.11169 | 21.47 | 4.24739 | 0.0179676 | 0.0938506 | 0.00221459 | 2(Loss) | true |
