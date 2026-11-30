
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 738.109 | 0.234184 | 7462.76ms | 1834197 | 40 | 1.23205e+09 | 2.36988e+06 | 0.135663 | 3.35403 | 1(Win) | true |
| Jsonifier (two-stage) | 664.891 | 0.204791 | 8089.21ms | 1834197 | 40 | 1.16111e+09 | 2.63085e+06 | 0.000647768 | 3.72311 | 2(Loss) | true |
| Glaze DID NOT CONVERGE | 582.608 | 0.286223 | 8919.23ms | 1834197 | 30 | 2.21549e+09 | 3.00241e+06 | 2.50943 | 4.24885 | -(Loss) | false |
| simdjson (ondemand) | 516.031 | 0.160854 | 10290.7ms | 1834197 | 160 | 4.75692e+09 | 3.38977e+06 | 0.935242 | 4.79702 | 4(Loss) | true |
