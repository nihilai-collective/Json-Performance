
----
### String Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/String%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 5392.85 | 0.132728 | 822.387ms | 4215 | 1280 | 1252.84 | 745.383 | 0.0671247 | 0.988835 | 4.84531 | 0.52764 | 0.000711558 | 6.87648e-05 | 2.72464e-05 | 1(Win) | true |
| simdjson (reflection) | 4384.16 | 0.135796 | 840.192ms | 4215 | 2560 | 3968.59 | 916.877 | 0.26116 | 1.19457 | 6.24887 | 0.71815 | 0.000610913 | 5.00445e-05 | 1.66815e-05 | 2(Loss) | true |
| Glaze | 2778.27 | 0.0364142 | 899.72ms | 4215 | 640 | 177.651 | 1446.85 | 0.0412365 | 1.87233 | 9.10605 | 1.49395 | 0.001045 | 3.78114e-05 | 9.6382e-06 | 3(Loss) | true |
