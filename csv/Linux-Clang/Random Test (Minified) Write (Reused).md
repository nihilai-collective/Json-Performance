
----
### Random Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 13340 | 0.0440581 | 4094.05ms | 461466 | 4890 | 1.03307e+06 | 32990.1 | 0.195146 | 0.377228 | 1.61066 | 0.233413 | 0.000572898 | 0.00912543 | 9.4174e-06 | 1(Win) | true |
| Glaze | 3872.8 | 0.197111 | 6206.98ms | 461466 | 2560 | 1.28438e+08 | 113636 | 0.0880906 | 1.27913 | 5.35474 | 0.788156 | 0.00989266 | 0.0115357 | 3.04989e-05 | 2(Loss) | true |
