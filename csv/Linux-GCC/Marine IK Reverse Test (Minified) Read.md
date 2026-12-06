
----
### Marine IK Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 807.893 | 0.0852535 | 6491.45ms | 1834197 | 30 | 1.02219e+08 | 2.16517e+06 | 0.696909 | 3.06446 | 1(Win) | true |
| Jsonifier (two-stage) | 797.498 | 0.0807133 | 6957.57ms | 1834197 | 30 | 9.40253e+07 | 2.19339e+06 | 0.632625 | 3.10432 | 2(Loss) | true |
| simdjson (reflection) | 687.428 | 0.0866123 | 7905.12ms | 1834197 | 30 | 1.4572e+08 | 2.54459e+06 | 0.100013 | 3.60149 | 3(Loss) | true |
| Glaze | 667.021 | 0.071988 | 8265.78ms | 1834197 | 40 | 1.42559e+08 | 2.62245e+06 | 0.128332 | 3.71169 | 4(Loss) | true |
| simdjson (ondemand) | 571.029 | 0.145132 | 9618.73ms | 1834197 | 160 | 3.16244e+09 | 3.06329e+06 | 0.563481 | 4.33547 | 5(Loss) | true |
