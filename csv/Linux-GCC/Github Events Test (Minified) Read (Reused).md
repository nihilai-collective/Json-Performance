
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2943.17 | 0.0860862 | 2114.3ms | 53331 | 2560 | 566546 | 17280.8 | 0.0332646 | 0.83994 | 1(Win) | true |
| Jsonifier (two-stage) | 2391.14 | 0.408086 | 2524.62ms | 53331 | 160 | 1.20552e+06 | 21270.4 | 0.0866945 | 1.03414 | 2(Loss) | true |
| simdjson (reflection) | 2019.22 | 0.0842145 | 3019.01ms | 53331 | 4890 | 2.20026e+06 | 25188.1 | 0.178132 | 1.22469 | 3(Loss) | true |
| Glaze | 1875.18 | 0.0895967 | 3256.16ms | 53331 | 4890 | 2.8878e+06 | 27123 | 1.06278 | 1.31901 | 4(Loss) | true |
| simdjson (ondemand) | 1487.96 | 0.344692 | 3934.27ms | 53331 | 80 | 1.11053e+06 | 34181.3 | 0.17199 | 1.66265 | 5(Loss) | true |
