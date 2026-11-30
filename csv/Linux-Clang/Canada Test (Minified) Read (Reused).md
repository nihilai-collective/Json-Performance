
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1123.1 | 0.0841235 | 7126.74ms | 2251027 | 160 | 4.13691e+08 | 1.91144e+06 | 0.103901 | 4.43281 | 24.7741 | 4.76263 | 0.00689382 | 0.0417906 | 5.05852e-05 | 1(Win) | true |
| Glaze | 996.157 | 0.0750811 | 7898.98ms | 2251027 | 160 | 4.18877e+08 | 2.15503e+06 | 0.0603694 | 4.99091 | 26.7582 | 4.69619 | 0.00946623 | 0.0398267 | 0.000132376 | 2(Loss) | true |
| Jsonifier (two-stage) | 979.091 | 0.24928 | 7984.74ms | 2251027 | 40 | 1.19495e+09 | 2.19259e+06 | 0.0937803 | 5.07802 | 27.2517 | 5.17671 | 0.0109183 | 0.0786802 | 5.79624e-05 | 3(Loss) | true |
| simdjson (ondemand) | 937.876 | 0.219682 | 8363.8ms | 2251027 | 30 | 7.58543e+08 | 2.28894e+06 | 0.263059 | 5.31614 | 26.3445 | 4.22825 | 0.0109524 | 0.0753407 | 0.000113992 | 4(Loss) | true |
