
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2622.57 | 0.0733821 | 5436.56ms | 1151920 | 320 | 3.02358e+07 | 418886 | 0.0863988 | 1.93506 | 8.45116 | 1.42478 | 0.00750317 | 0.0366068 | 9.0284e-06 | 1(Win) | true |
| simdjson (ondemand) | 2436.78 | 0.0721826 | 5815.15ms | 1151920 | 160 | 1.69433e+07 | 450823 | 0.0813217 | 2.07319 | 8.77192 | 1.33042 | 0.00823414 | 0.038442 | 8.10603e-06 | 2(Loss) | true |
