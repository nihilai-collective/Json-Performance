
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1616.67 | 0.033699 | 7196.03ms | 461466 | 1280 | 1.07715e+07 | 272218 | 0.0576244 | 3.11892 | 14.7646 | 2.81608 | 0.00847592 | 0.041585 | 0.000276102 | 1(Win) | true |
| simdjson (reflection) | 1195.78 | 0.118309 | 9650.61ms | 461466 | 320 | 6.06683e+07 | 368033 | 0.228191 | 4.19476 | 18.4539 | 3.18557 | 0.00968305 | 0.0632624 | 0.000340044 | 2(Loss) | true |
| Jsonifier (two-stage) | 1127.82 | 0.0489927 | 5067.57ms | 461466 | 640 | 2.33909e+07 | 390213 | 0.2109 | 4.46018 | 19.6352 | 3.42785 | 0.0208317 | 0.0793996 | 0.000210951 | 3(Loss) | true |
| Glaze | 1046.37 | 0.0893502 | 5418.79ms | 461466 | 640 | 9.03821e+07 | 420587 | 0.509593 | 4.78229 | 20.1251 | 3.93415 | 0.0240455 | 0.0297161 | 0.000193991 | 4(Loss) | true |
| simdjson (ondemand) | 979.159 | 0.0755634 | 5808.29ms | 461466 | 640 | 7.38204e+07 | 449455 | 0.172223 | 5.11152 | 20.181 | 3.56395 | 0.0117286 | 0.0909743 | 0.000185394 | 5(Loss) | true |
