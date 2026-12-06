
----
### Canada Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1904 | 0.124917 | 8386.92ms | 5373214 | 80 | 9.04206e+08 | 2.69134e+06 | 0.0912879 | 2.65213 | 13.2657 | 2.58388 | 0.00543582 | 0.099835 | 0.000464782 | 1(Win) | true |
| simdjson (ondemand) | 1703.69 | 0.0881983 | 9404.12ms | 5373214 | 160 | 1.12598e+09 | 3.00777e+06 | 0.0666071 | 2.97277 | 14.9857 | 2.63294 | 0.00539982 | 0.11979 | 0.00121255 | 2(Loss) | true |
