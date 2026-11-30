
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 828.086 | 0.185179 | 6549.69ms | 1834197 | 30 | 4.59035e+08 | 2.11237e+06 | 0.236587 | 2.98972 | 1(Win) | true |
| Jsonifier (two-stage) | 739.309 | 0.139328 | 7384.57ms | 1834197 | 80 | 8.69378e+08 | 2.36603e+06 | 0.924156 | 3.3486 | 2(Loss) | true |
| simdjson (reflection) | 650.905 | 0.085361 | 8400.94ms | 1834197 | 80 | 4.20985e+08 | 2.68738e+06 | 0.0821997 | 3.8034 | 3(Loss) | true |
| Glaze | 618.751 | 0.174161 | 8679.78ms | 1834197 | 80 | 1.93934e+09 | 2.82703e+06 | 0.395437 | 4.00119 | 4(Loss) | true |
| simdjson (ondemand) | 540.462 | 0.181967 | 10317.4ms | 1834197 | 30 | 1.04056e+09 | 3.23654e+06 | 2.05207 | 4.58053 | 5(Loss) | true |
