
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2102.41 | 0.160288 | 760.664ms | 905 | 4890 | 2117.27 | 410.517 | 0.0430389 | 2.65444 | 13.2398 | 2.0442 | 0.00111989 | 9.98768e-05 | 1.26541e-05 | 1(Win) | true |
| Glaze | 1553.97 | 0.180267 | 775.146ms | 905 | 80 | 80.1924 | 555.4 | 0.175858 | 3.49465 | 16.9249 | 2.17127 | 0.00124309 | 0.000179558 | 4.14365e-05 | 2(Loss) | true |
| simdjson (ondemand) | 475.461 | 0.0863529 | 905.201ms | 905 | 4890 | 12015.2 | 1815.24 | 0.0711075 | 10.8328 | 49.8851 | 9.69614 | 0.0506509 | 0.000193653 | 4.15777e-05 | 3(Loss) | true |
