
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 730.111 | 0.26525 | 7389.89ms | 1834197 | 40 | 1.61542e+09 | 2.39583e+06 | 0.728825 | 3.39047 | 1(Win) | true |
| Jsonifier (two-stage) | 713.416 | 0.201336 | 7746.39ms | 1834197 | 80 | 1.94957e+09 | 2.4519e+06 | 0.029901 | 3.4699 | 2(Loss) | true |
| Glaze | 592.249 | 0.489934 | 9257.63ms | 1834197 | 160 | 3.35027e+10 | 2.95353e+06 | 0.128544 | 4.17986 | 3(Loss) | true |
| simdjson (ondemand) | 520.166 | 0.20192 | 5074.68ms | 1834197 | 80 | 3.68856e+09 | 3.36282e+06 | 1.22516 | 4.75917 | 4(Loss) | true |
