
----
### Twitter Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2595.66 | 0.150751 | 9994.78ms | 466906 | 30 | 2.00633e+06 | 171547 | 0.00122414 | 1.94634 | 5.82132 | 0.962971 | 0.00781228 | 0.00233373 | 3.03416e-05 | 1(Win) | true |
| Glaze | 2231.98 | 0.0970646 | 5986.76ms | 466906 | 640 | 2.39982e+07 | 199498 | 0.05518 | 2.23895 | 8.9833 | 1.5422 | 0.00765644 | 0.00184172 | 2.0832e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1985.77 | 0.098324 | 6666.45ms | 466906 | 640 | 3.11102e+07 | 224234 | 0.0670271 | 2.53365 | 8.1036 | 1.16855 | 0.0123576 | 0.00914688 | 3.26317e-05 | 3(Loss) | true |
| simdjson (reflection) | 1847.03 | 0.164337 | 7092.64ms | 466906 | 320 | 5.02264e+07 | 241077 | 0.00793378 | 2.70809 | 9.04813 | 1.26591 | 0.00935323 | 0.021844 | 5.96814e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1347.58 | 0.13392 | 9382.46ms | 466906 | 320 | 6.26593e+07 | 330426 | 0.0386379 | 3.71765 | 11.7261 | 2.44239 | 0.010311 | 0.015744 | 3.26417e-05 | 5(Loss) | true |
