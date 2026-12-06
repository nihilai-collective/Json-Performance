
----
### Random Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 981.743 | 0.0463344 | 6583.72ms | 461466 | 320 | 1.38052e+07 | 448272 | 0.0293951 | 5.1667 | 25.2415 | 4.79376 | 0.00907433 | 0.0152743 | 6.29786e-06 | 1(Win) | true |
| simdjson (ondemand) | 525.147 | 0.0880281 | 5714.47ms | 461466 | 320 | 1.74145e+08 | 838029 | 0.146471 | 9.52854 | 40.883 | 8.00912 | 0.0311922 | 0.0257873 | 1.21352e-05 | 2(Loss) | true |
