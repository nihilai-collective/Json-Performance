
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 938.266 | 0.130094 | 7117.92ms | 2251027 | 80 | 7.08786e+08 | 2.28799e+06 | 0.0892043 | 5.30911 | 29.7115 | 5.95898 | 0.0074798 | 0.0645626 | 4.67176e-05 | 1(Win) | true |
| Glaze | 843.192 | 0.0790599 | 7924.67ms | 2251027 | 160 | 6.48249e+08 | 2.54598e+06 | 0.00322214 | 5.89488 | 31.7339 | 5.89824 | 0.0102222 | 0.0634292 | 0.000348591 | 2(Loss) | true |
| Jsonifier (two-stage) | 835.864 | 0.103608 | 7988.1ms | 2251027 | 160 | 1.13291e+09 | 2.5683e+06 | 0.0649345 | 5.95881 | 32.1364 | 6.3581 | 0.0114192 | 0.102388 | 0.000393606 | 3(Loss) | true |
| simdjson (ondemand) | 787.323 | 0.178174 | 8491.12ms | 2251027 | 30 | 7.08052e+08 | 2.72664e+06 | 0.121894 | 6.31642 | 31.2829 | 5.41951 | 0.0146138 | 0.108031 | 0.000234574 | 4(Loss) | true |
