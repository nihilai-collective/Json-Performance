
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 789.371 | 0.518998 | 6901.95ms | 1834197 | 160 | 2.11632e+10 | 2.21597e+06 | 0.507299 | 3.13621 | 1(Win) | true |
| Jsonifier (two-stage) | 738.991 | 0.475947 | 7428.62ms | 1834197 | 160 | 2.03072e+10 | 2.36705e+06 | 0.194372 | 3.34999 | 2(Loss) | true |
| simdjson (reflection) | 647.481 | 0.140167 | 8463.52ms | 1834197 | 160 | 2.29428e+09 | 2.70159e+06 | 0.302742 | 3.82365 | 3(Loss) | true |
| Glaze | 639.587 | 0.323879 | 8700.46ms | 1834197 | 40 | 3.13848e+09 | 2.73493e+06 | 0.80174 | 3.87083 | 4(Loss) | true |
| simdjson (ondemand) | 538.608 | 0.602573 | 10214.5ms | 1834197 | 30 | 1.14891e+10 | 3.24768e+06 | 0.317273 | 4.59654 | 5(Loss) | true |
