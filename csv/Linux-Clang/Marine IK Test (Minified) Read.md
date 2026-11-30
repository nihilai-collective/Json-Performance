
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 712.817 | 0.0898844 | 7640.62ms | 1834197 | 80 | 3.8922e+08 | 2.45396e+06 | 0.0336594 | 7.05586 | 31.1226 | 6.05767 | 0.0383251 | 0.13077 | 0.00459532 | 1(Win) | true |
| simdjson (ondemand) | 595.577 | 0.0459726 | 9203.48ms | 1834197 | 160 | 2.91698e+08 | 2.93703e+06 | 0.294924 | 8.46468 | 36.8533 | 6.28528 | 0.0395535 | 0.139643 | 0.00377558 | 2(Loss) | true |
