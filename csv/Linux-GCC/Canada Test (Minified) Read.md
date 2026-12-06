
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14451.4 | 0.0187833 | 8037.32ms | 2251027 | 2560 | 1.99308e+06 | 148550 | 0.0942421 | 0.354345 | 1.67877 | 0.110613 | 0.00205578 | 0.0244505 | 7.39767e-07 | 1(Win) | true |
| simdjson (stage-1) | 11896.9 | 0.0128143 | 9675.35ms | 2251027 | 2560 | 1.36874e+06 | 180446 | 0.0444812 | 0.432408 | 2.1019 | 0.0806473 | 0.00140988 | 0.0244296 | 1.30912e-06 | 2(Loss) | true |
