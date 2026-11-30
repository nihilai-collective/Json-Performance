
----
### Apache Builds Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3272.45 | 0.0596284 | 5682.7ms | 124597 | 2560 | 1.20009e+06 | 36310.7 | 0.0116246 | 1.53041 | 7.53362 | 1.47104 | 0.00430351 | 9.50251e-06 | 4.68385e-06 | 1(Win) | true |
| Jsonifier (two-stage) | 2500.14 | 0.0546823 | 6805.65ms | 124597 | 2560 | 1.72911e+06 | 47527.4 | 0.1349 | 2.00933 | 9.93949 | 1.62446 | 0.00750319 | 1.88012e-05 | 1.09227e-05 | 2(Loss) | true |
| Glaze | 2223.78 | 0.0999896 | 7395.01ms | 124597 | 640 | 1.82693e+06 | 53433.8 | 0.0481434 | 2.24655 | 11.0045 | 2.11243 | 0.0101183 | 6.45832e-06 | 2.08171e-06 | 3(Loss) | true |
| simdjson (ondemand) | 2120.46 | 0.107776 | 7640.68ms | 124597 | 640 | 2.33443e+06 | 56037.4 | 0.0874793 | 2.36229 | 10.173 | 1.72222 | 0.0056997 | 9.71883e-06 | 4.84061e-06 | 4(Loss) | true |
