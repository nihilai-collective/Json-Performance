
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2584.51 | 0.129784 | 8434.44ms | 7351818 | 80 | 9.91665e+08 | 2.71279e+06 | 0.157491 | 1.93429 | 8.61791 | 1.57514 | 0.00982893 | 0.0606588 | 0.000648273 | 1(Win) | true |
| Jsonifier | 2334.37 | 0.0795854 | 9333.27ms | 7351818 | 160 | 9.14192e+08 | 3.00349e+06 | 0.0273184 | 2.15656 | 8.94668 | 1.93546 | 0.00627468 | 0.0333633 | 0.00182598 | 2(Loss) | true |
| simdjson (ondemand) | 2131.86 | 0.345011 | 10254.2ms | 7351818 | 30 | 3.86242e+09 | 3.28879e+06 | 0.191233 | 2.35848 | 10.0979 | 1.59521 | 0.00992416 | 0.060708 | 0.00246251 | 3(Loss) | true |
| Glaze | 2093.19 | 0.131684 | 5039.36ms | 7351818 | 80 | 1.55643e+09 | 3.34954e+06 | 0.115408 | 2.3764 | 11.0338 | 2.24421 | 0.00916601 | 0.0330263 | 0.000624131 | 4(Loss) | true |
