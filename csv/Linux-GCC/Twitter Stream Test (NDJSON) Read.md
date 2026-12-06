
----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1969.37 | 0.0583671 | 7090.96ms | 4219120 | 160 | 2.27534e+08 | 2.04313e+06 | 0.177005 | 2.56199 | 9.07725 | 1.51489 | 0.0168367 | 0.0540121 | 0.000208345 | 1(Win) | true |
| simdjson (ondemand) | 1822.76 | 0.0759184 | 7625.35ms | 4219120 | 160 | 4.49364e+08 | 2.20746e+06 | 0.169264 | 2.75249 | 9.39657 | 1.54797 | 0.0149901 | 0.0539207 | 0.000767078 | 2(Loss) | true |
