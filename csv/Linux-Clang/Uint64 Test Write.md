
----
### Uint64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 301.731 | 0.156585 | 1123.28ms | 1213 | 30 | 1081.2 | 3833.9 | 0.0582183 | 16.9383 | 77.2259 | 16.0313 | 0.028222 | 5.49602e-05 | 0 | 1(Win) | true |
| Glaze | 268.049 | 0.189677 | 1162.95ms | 1213 | 640 | 42885 | 4315.66 | 0.222869 | 19.0072 | 90.8318 | 18.3718 | 0.0275144 | 0.00039932 | 0.000180338 | 2(Loss) | true |
