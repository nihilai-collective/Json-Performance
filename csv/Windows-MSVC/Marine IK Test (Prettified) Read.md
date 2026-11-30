
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2256.25 | 0.0841357 | 9698.81ms | 7351818 | 40 | 2.73425e+08 | 3.10748e+06 | 0.200617 | 1.34699 | 1(Win) | true |
| Jsonifier | 2163.26 | 0.0804247 | 10093.8ms | 7351818 | 30 | 2.03833e+08 | 3.24106e+06 | 0.0391694 | 1.40491 | 2(Loss) | true |
| simdjson (ondemand) | 1314.23 | 0.423497 | 7983.94ms | 7351818 | 80 | 4.08352e+10 | 5.33484e+06 | 0.195639 | 2.31259 | 3(Loss) | true |
| Glaze | 1127.51 | 0.364763 | 9361.29ms | 7351818 | 40 | 2.05792e+10 | 6.21834e+06 | 0.0305723 | 2.6956 | 4(Loss) | true |
