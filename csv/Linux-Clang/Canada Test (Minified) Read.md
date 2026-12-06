
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 886.126 | 0.192165 | 7515.12ms | 2251027 | 40 | 8.66924e+08 | 2.42262e+06 | 0.0496592 | 5.6994 | 29.6415 | 5.71484 | 0.0140642 | 0.0984475 | 0.000319399 | 1(Win) | true |
| simdjson (ondemand) | 810.84 | 0.103652 | 8222.87ms | 2251027 | 160 | 1.20493e+09 | 2.64756e+06 | 0.102568 | 6.20839 | 31.3043 | 5.42765 | 0.0119954 | 0.0992252 | 0.00016234 | 2(Loss) | true |
