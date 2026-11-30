
----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3959.31 | 0.127776 | 7909.12ms | 10548466 | 160 | 1.6864e+09 | 2.5408e+06 | 0.163682 | 1.27243 | 4.24141 | 0.696745 | 0.0113067 | 0.0172299 | 0.000734843 | 1(Win) | true |
| simdjson (ondemand) | 3670.76 | 0.0885865 | 8535.41ms | 10548466 | 160 | 9.43023e+08 | 2.74052e+06 | 0.181884 | 1.37874 | 4.6488 | 0.75738 | 0.00899356 | 0.0173746 | 0.000756282 | 2(Loss) | true |
