
----
### Canada Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 950.051 | 0.541923 | 8457.84ms | 2251027 | 160 | 2.39918e+10 | 2.25961e+06 | 0.187922 | 2.60596 | 1(Win) | true |
| Glaze | 889.489 | 0.102001 | 9423.62ms | 2251027 | 80 | 4.84822e+08 | 2.41346e+06 | 0.0470651 | 2.78344 | 2(Loss) | true |
| Jsonifier (two-stage) | 873.471 | 0.202071 | 9344.16ms | 2251027 | 30 | 7.39937e+08 | 2.45772e+06 | 0.351366 | 2.83429 | 3(Loss) | true |
| simdjson (ondemand) | 815.124 | 0.132145 | 9986.42ms | 2251027 | 160 | 1.93792e+09 | 2.63364e+06 | 0.19496 | 3.03724 | 4(Loss) | true |
