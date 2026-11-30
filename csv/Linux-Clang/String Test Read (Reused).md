
----
### String Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/String%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/String%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1865.55 | 0.377404 | 259.222ms | 4215 | 2560 | 169292 | 2154.72 | 0.107147 | 1.31027 | 1(Win) | true |
| Glaze | 1225.07 | 0.0697491 | 375.383ms | 4215 | 40 | 209.512 | 3281.22 | 0.251299 | 2.00396 | 2(Loss) | true |
| simdjson (ondemand) | 926.928 | 0.140179 | 476.041ms | 4215 | 40 | 1478.19 | 4336.62 | 0.163797 | 2.65412 | 3(Loss) | true |
