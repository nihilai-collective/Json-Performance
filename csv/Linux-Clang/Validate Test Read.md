
----
### Validate Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Validate%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Validate%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3179.29 | 0.195971 | 5028.06ms | 631514 | 1280 | 1.764e+08 | 189432 | 0.521441 | 1.57227 | 6.90236 | 1.2083 | 0.00847701 | 0.000114295 | 8.99005e-06 | 1(Win) | true |
| Glaze | 2673.12 | 0.0486991 | 5990.76ms | 631514 | 1280 | 1.54092e+07 | 225302 | 0.160159 | 1.88471 | 8.44884 | 1.51664 | 0.00335463 | 1.04672e-05 | 2.81813e-06 | 2(Loss) | true |
