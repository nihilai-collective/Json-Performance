
----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1746.8 | 0.11633 | 7863.91ms | 4219119 | 80 | 5.7442e+08 | 2.30345e+06 | 0.00927173 | 2.8836 | 10.3427 | 1.82224 | 0.0165785 | 0.0534711 | 0.000571141 | 1(Win) | true |
| simdjson (ondemand) | 1501.02 | 0.109137 | 9038.6ms | 4219119 | 80 | 6.84703e+08 | 2.68062e+06 | 0.0754689 | 3.36744 | 11.9776 | 1.94951 | 0.0164018 | 0.0563903 | 0.000231986 | 2(Loss) | true |
