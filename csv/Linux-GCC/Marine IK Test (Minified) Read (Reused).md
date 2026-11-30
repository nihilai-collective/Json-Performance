
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 930.899 | 0.20484 | 6624.09ms | 1834197 | 30 | 4.44465e+08 | 1.87907e+06 | 0.0875623 | 2.65953 | 1(Win) | true |
| Jsonifier (two-stage) | 818.163 | 0.380049 | 7509.89ms | 1834197 | 30 | 1.98068e+09 | 2.13799e+06 | 0.96487 | 3.02597 | 2(Loss) | true |
| simdjson (reflection) | 714.438 | 0.609486 | 8245.67ms | 1834197 | 40 | 8.90739e+09 | 2.4484e+06 | 0.266958 | 3.46531 | 3(Loss) | true |
| Glaze | 680.229 | 0.105893 | 8835.5ms | 1834197 | 80 | 5.93208e+08 | 2.57152e+06 | 0.558395 | 3.63961 | 4(Loss) | true |
| simdjson (ondemand) | 608.097 | 0.150096 | 9811.28ms | 1834197 | 30 | 5.59246e+08 | 2.87656e+06 | 0.211874 | 4.07123 | 5(Loss) | true |
