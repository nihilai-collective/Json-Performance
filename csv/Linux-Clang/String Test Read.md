
----
### String Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 3647.59 | 0.0847339 | 822.267ms | 4215 | 320 | 279.028 | 1102.03 | 0.201171 | 1.4671 | 7.22088 | 0.951839 | 0.00156732 | 1.8535e-05 | 8.1554e-06 | 1(Win) | true |
| simdjson (stage-1) | 3326.05 | 0.0509342 | 830.985ms | 4215 | 4890 | 1852.96 | 1208.56 | 0.100442 | 1.59802 | 8.30558 | 0.879004 | 0.00130399 | 3.03231e-05 | 8.10233e-06 | 2(Loss) | true |
