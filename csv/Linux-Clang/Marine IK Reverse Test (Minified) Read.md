
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 814.966 | 0.151678 | 6681.97ms | 1834197 | 80 | 8.47904e+08 | 2.14638e+06 | 0.00420516 | 6.17057 | 25.3566 | 5.31781 | 0.0260732 | 0.081578 | 0.000208306 | 1(Win) | true |
| Jsonifier (two-stage) | 726.17 | 0.10523 | 7528.25ms | 1834197 | 80 | 5.14022e+08 | 2.40884e+06 | 0.327894 | 6.91608 | 30.9681 | 6.16508 | 0.0360267 | 0.144576 | 0.000339576 | 2(Loss) | true |
| Glaze | 692.994 | 0.194419 | 7858.11ms | 1834197 | 40 | 9.63322e+08 | 2.52416e+06 | 0.227279 | 7.21091 | 32.0075 | 6.4986 | 0.0353199 | 0.081955 | 0.000711279 | 3(Loss) | true |
| simdjson (ondemand) | 585.267 | 0.0742654 | 9299.07ms | 1834197 | 160 | 7.88274e+08 | 2.98877e+06 | 0.233285 | 8.56881 | 36.8572 | 6.23462 | 0.0413296 | 0.147268 | 0.000922689 | 4(Loss) | true |
