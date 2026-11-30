
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1818.1 | 0.0826742 | 8077.3ms | 461466 | 640 | 2.56308e+07 | 242059 | 0.145287 | 2.77199 | 10.3855 | 1.98171 | 0.0181579 | 0.00503308 | 3.18753e-05 | 1(Win) | true |
| Glaze | 1563.97 | 0.23057 | 9146.4ms | 461466 | 160 | 6.7352e+07 | 281393 | 0.0765175 | 3.2043 | 15.2074 | 2.89944 | 0.0114592 | 0.00765602 | 1.40314e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1543.67 | 0.0983642 | 9239.07ms | 461466 | 640 | 5.03301e+07 | 285093 | 0.100195 | 3.2514 | 15.414 | 2.51766 | 0.0153192 | 0.0249375 | 3.37545e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1016.54 | 0.168099 | 6419.99ms | 461466 | 320 | 1.69477e+08 | 432929 | 0.137402 | 4.89277 | 21.4662 | 3.52371 | 0.00343801 | 0.029557 | 6.81524e-05 | 4(Loss) | true |
