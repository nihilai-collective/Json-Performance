
----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1552.39 | 0.0521644 | 9496.53ms | 1151920 | 320 | 4.36056e+07 | 707656 | 0.0872295 | 3.27178 | 15.6915 | 3.19848 | 0.00752264 | 0.0379441 | 1.22214e-05 | 1(Win) | true |
| simdjson (ondemand) | 960.505 | 0.043588 | 7483.36ms | 1151920 | 320 | 7.95295e+07 | 1.14373e+06 | 0.0123826 | 5.2694 | 28.6196 | 5.57972 | 0.0109607 | 0.0728665 | 1.16979e-05 | 2(Loss) | true |
