
----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 769.48 | 0.137006 | 8218.23ms | 4219120 | 30 | 1.53975e+09 | 5.22907e+06 | 0.00593576 | 6.61443 | 25.6046 | 4.71197 | 0.0215916 | 0.0547686 | 0.000517636 | 1(Win) | true |
| simdjson (ondemand) | 296.239 | 0.0891229 | 9662.56ms | 4219120 | 40 | 5.86137e+09 | 1.35825e+07 | 0.0892313 | 17.0538 | 70.1531 | 12.1612 | 0.0792475 | 0.0549216 | 0.00372901 | 2(Loss) | true |
