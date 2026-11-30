
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2163.66 | 0.228486 | 903.445ms | 3223 | 40 | 421.426 | 1420.6 | 0.0515947 | 2.40512 | 9.63109 | 1.76792 | 0.00113249 | 1.55135e-05 | 0 | 1(Win) | true |
| Jsonifier (two-stage) | 1586.18 | 0.14131 | 953.164ms | 3223 | 4890 | 36666.6 | 1937.79 | 0.259576 | 3.23974 | 13.4307 | 2.21129 | 0.00104642 | 9.66976e-05 | 2.85524e-05 | 2(Loss) | true |
| Glaze | 1569.35 | 0.177243 | 955.604ms | 3223 | 2560 | 30850.4 | 1958.58 | 0.0429386 | 3.2789 | 13.4353 | 2.45206 | 0.00109128 | 7.79311e-05 | 2.48458e-05 | 3(Loss) | true |
| simdjson (ondemand) | 1090.93 | 0.163029 | 1043.84ms | 3223 | 2560 | 54012.9 | 2817.5 | 0.057889 | 4.69617 | 17.9255 | 2.72231 | 0.00187447 | 8.96874e-05 | 2.35126e-05 | 4(Loss) | true |
