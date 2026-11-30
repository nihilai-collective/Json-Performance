
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1293.71 | 0.165775 | 1050.07ms | 4215 | 320 | 8489.98 | 3107.13 | 0.109105 | 3.9574 | 17.9174 | 3.20024 | 0.00140718 | 4.4484e-05 | 6.6726e-06 | 1(Win) | true |
| simdjson (ondemand) | 917.512 | 0.110668 | 1173.29ms | 4215 | 2560 | 60180.8 | 4381.13 | 0.0157612 | 5.57671 | 23.8916 | 4.2987 | 0.00324279 | 0.000126501 | 6.74674e-05 | 2(Loss) | true |
| Glaze | 906.664 | 0.0832943 | 1182.47ms | 4215 | 2560 | 34911.9 | 4433.55 | 0.209993 | 5.61433 | 24.9208 | 5.06548 | 0.00317523 | 6.60773e-05 | 2.02031e-05 | 3(Loss) | true |
