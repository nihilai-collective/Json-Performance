
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3716.71 | 0.143255 | 824.124ms | 4215 | 160 | 384.074 | 1081.53 | 0.327574 | 1.43585 | 7.30819 | 1.00261 | 0.00152728 | 2.81732e-05 | 1.4828e-06 | 1(Win) | true |
| simdjson (stage-1) | 3198.31 | 0.0965906 | 839.324ms | 4215 | 30 | 44.2126 | 1256.83 | 0.0397667 | 1.63098 | 8.30558 | 0.879004 | 0.0013444 | 1.58165e-05 | 0 | 2(Loss) | true |
