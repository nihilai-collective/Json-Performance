
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1689.13 | 0.0530386 | 7507.7ms | 2090326 | 80 | 3.13458e+07 | 1.18019e+06 | 0.0459704 | 2.99044 | 9.88918 | 0.875141 | 0.00516704 | 0.0520955 | 0.000382811 | 1(Win) | true |
| simdjson (reflection) | 1578.09 | 0.0632858 | 8030.51ms | 2090326 | 320 | 2.04517e+08 | 1.26323e+06 | 0.0624907 | 3.18151 | 10.1382 | 0.578319 | 0.00485295 | 0.0509427 | 0.000101189 | 2(Loss) | true |
| Glaze | 1516.2 | 0.127674 | 8313.3ms | 2090234 | 40 | 1.12704e+08 | 1.31474e+06 | 0.09752 | 3.2891 | 9.5901 | 0.597292 | 0.011742 | 0.0437896 | 0.000150222 | 3(Loss) | true |
