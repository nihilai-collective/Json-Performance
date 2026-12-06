
----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4482.64 | 0.154458 | 6981.35ms | 10548466 | 30 | 3.60458e+08 | 2.24417e+06 | 0.0398578 | 1.12927 | 4.035 | 0.659317 | 0.0112798 | 0.0174331 | 1.78794e-05 | 1(Win) | true |
| simdjson (ondemand) | 4088.64 | 0.125517 | 7698.26ms | 10548466 | 160 | 1.52596e+09 | 2.46043e+06 | 0.0568526 | 1.2456 | 4.48857 | 0.722473 | 0.00843891 | 0.0175245 | 0.00032344 | 2(Loss) | true |
