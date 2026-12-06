
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2875.34 | 0.0746008 | 2677.39ms | 65103 | 4890 | 1.26888e+06 | 21592.9 | 0.286832 | 0.859984 | 1(Win) | true |
| Jsonifier (two-stage) | 2224.99 | 0.064345 | 3318.3ms | 65103 | 4890 | 1.57647e+06 | 27904.4 | 0.163347 | 1.11163 | 2(Loss) | true |
| Glaze | 1852.41 | 0.311532 | 3916.15ms | 65103 | 160 | 1.74443e+06 | 33517 | 0.031858 | 1.33548 | 3(Loss) | true |
| simdjson (ondemand) | 1323.9 | 0.156793 | 5079.94ms | 65103 | 320 | 1.7302e+06 | 46897.1 | 0.019188 | 1.86901 | 4(Loss) | true |
