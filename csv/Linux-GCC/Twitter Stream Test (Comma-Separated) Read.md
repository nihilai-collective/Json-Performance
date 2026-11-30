
----
### Twitter Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1880.25 | 0.126107 | 7438.46ms | 4219119 | 30 | 2.18483e+08 | 2.13997e+06 | 0.0404063 | 2.68434 | 9.86072 | 1.76437 | 0.0170324 | 0.0526178 | 0.000581543 | 1(Win) | true |
| simdjson (ondemand) | 1479.88 | 0.0706303 | 9267.56ms | 4219119 | 80 | 2.95027e+08 | 2.71891e+06 | 0.0436703 | 3.39681 | 11.8221 | 2.29051 | 0.0160683 | 0.0556051 | 0.000539968 | 2(Loss) | true |
