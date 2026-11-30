
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 6343.33 | 0.0857029 | 9546.81ms | 10018896 | 160 | 2.66634e+08 | 1.50627e+06 | 0.191505 | 0.790036 | 3.30089 | 0.514087 | 0.000895392 | 0.0248181 | 0.000191085 | 1(Win) | true |
| Glaze | 3681.03 | 0.11157 | 8018.75ms | 9930228 | 160 | 1.31824e+09 | 2.57271e+06 | 0.122105 | 1.36649 | 4.21672 | 0.484711 | 0.00107395 | 0.0412517 | 0.00134062 | 2(Loss) | true |
