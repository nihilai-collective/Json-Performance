
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14224.1 | 0.0386838 | 8129.14ms | 2251027 | 640 | 2.18148e+06 | 150924 | 0.194447 | 0.355552 | 1.67877 | 0.110613 | 0.00214758 | 0.0246708 | 3.31515e-06 | 1(Win) | true |
| simdjson (stage-1) | 11744.6 | 0.0225982 | 9795.26ms | 2251027 | 2560 | 4.36794e+06 | 182786 | 0.0219199 | 0.432703 | 2.1019 | 0.0806473 | 0.0014162 | 0.0246468 | 2.54485e-06 | 2(Loss) | true |
