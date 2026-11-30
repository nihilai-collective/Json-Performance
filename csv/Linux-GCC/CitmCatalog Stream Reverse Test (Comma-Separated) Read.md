
----
### CitmCatalog Stream Reverse Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Stream%20Reverse%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 844.674 | 0.062601 | 8024.46ms | 4525119 | 80 | 8.1834e+08 | 5.10906e+06 | 0.106531 | 6.00279 | 29.8366 | 6.04088 | 0.0151871 | 0.0780172 | 0.00143732 | 1(Win) | true |
| simdjson (ondemand) | 518.282 | 0.0968104 | 6018.3ms | 4525119 | 30 | 1.94937e+09 | 8.32654e+06 | 0.00883519 | 9.77184 | 46.4372 | 9.68018 | 0.0287305 | 0.0942945 | 0.00862805 | 2(Loss) | true |
