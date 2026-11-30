
----
### Large Amazon Cellphones Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Large%20Amazon%20Cellphones%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4752.82 | 0.0786481 | 6599.7ms | 10548466 | 160 | 4.43377e+08 | 2.1166e+06 | 0.244904 | 1.0643 | 3.90627 | 0.647728 | 0.0104712 | 0.0174343 | 0.000147478 | 1(Win) | true |
| simdjson (ondemand) | 3990.87 | 0.085989 | 7813.57ms | 10548466 | 160 | 7.51707e+08 | 2.5207e+06 | 0.186688 | 1.26764 | 4.45434 | 0.707813 | 0.00854607 | 0.0179075 | 0.000876998 | 2(Loss) | true |
