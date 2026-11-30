
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 7144.13 | 0.0457407 | 7402.86ms | 500299 | 2560 | 2.38895e+06 | 66785.2 | 0.0711542 | 0.695226 | 2.45083 | 0.240934 | 0.00160475 | 0.0019475 | 9.94405e-06 | 1(Win) | true |
| Glaze | 5617.7 | 0.121223 | 9265.97ms | 500299 | 1280 | 1.35683e+07 | 84931.9 | 0.0269737 | 0.883863 | 4.17823 | 0.582038 | 0.0011022 | 0.00270846 | 2.38201e-05 | 2(Loss) | true |
