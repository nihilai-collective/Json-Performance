
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 916.95 | 0.0371627 | 1170.04ms | 4215 | 4890 | 12978.6 | 4383.81 | 0.0244793 | 5.57395 | 25.791 | 4.30131 | 0.00342797 | 6.12284e-05 | 1.92127e-05 | 1(Win) | true |
| Jsonifier (generic) | 824.078 | 0.104818 | 1200.27ms | 4215 | 80 | 2091.34 | 4877.86 | 0.0115304 | 6.18753 | 21.3658 | 4.90581 | 0.00276987 | 3.85528e-05 | 1.4828e-05 | 2(Loss) | true |
