
----
### Int64 Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1334.11 | 0.0623315 | 820.537ms | 1313 | 2560 | 876.198 | 938.586 | 0.376016 | 3.95747 | 15.9767 | 2.67867 | 0.00167823 | 0.000181181 | 6.09887e-05 | 1(Win) | true |
| simdjson (reflection) | 355.711 | 0.0757997 | 1081.09ms | 1313 | 2560 | 18226.8 | 3520.21 | 0.0510186 | 14.3548 | 69.0031 | 14.8591 | 0.013469 | 0.000533725 | 0.000293341 | 2(Loss) | true |
| Glaze | 301.818 | 0.069954 | 1137.47ms | 1313 | 160 | 1347.67 | 4148.77 | 0.0782751 | 16.9158 | 80.3846 | 16.6687 | 0.0267708 | 0.000261805 | 1.90404e-05 | 3(Loss) | true |
