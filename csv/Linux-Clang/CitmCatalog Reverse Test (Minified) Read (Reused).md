
----
### CitmCatalog Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 748.566 | 0.0512581 | 8602.75ms | 500299 | 320 | 3.41566e+07 | 637381 | 0.0785606 | 6.7643 | 34.2096 | 7.13151 | 0.0160973 | 0.0068414 | 2.65779e-05 | 1(Win) | true |
| simdjson (ondemand) | 437.229 | 0.167027 | 7162.91ms | 500299 | 40 | 1.32884e+08 | 1.09124e+06 | 0.110312 | 11.6791 | 64.4209 | 12.7901 | 0.0258787 | 0.0103288 | 4.0076e-05 | 2(Loss) | true |
