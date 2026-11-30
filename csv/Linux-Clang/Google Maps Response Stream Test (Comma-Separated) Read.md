
----
### Google Maps Response Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1122.93 | 0.112537 | 5688.61ms | 4203058 | 30 | 4.84101e+08 | 3.56954e+06 | 0.215013 | 4.51075 | 19.9715 | 3.82067 | 0.0199196 | 0.0888106 | 0.00397774 | 1(Win) | true |
| simdjson (ondemand) | 816.41 | 0.0503796 | 7742.36ms | 4203058 | 80 | 4.89455e+08 | 4.90973e+06 | 0.0862844 | 6.18565 | 24.2913 | 4.3594 | 0.028158 | 0.104553 | 0.00786785 | 2(Loss) | true |
