
----
### CitmCatalog Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1510.92 | 0.0488774 | 9821.93ms | 1151920 | 320 | 4.04136e+07 | 727078 | 0.0184768 | 3.34646 | 15.9639 | 3.21893 | 0.00808192 | 0.0328912 | 4.25187e-05 | 1(Win) | true |
| simdjson (ondemand) | 956.041 | 0.0977863 | 7524.8ms | 1151920 | 40 | 5.0502e+07 | 1.14907e+06 | 0.00747473 | 5.28258 | 28.6366 | 5.58773 | 0.0123982 | 0.0629997 | 3.64609e-05 | 2(Loss) | true |
