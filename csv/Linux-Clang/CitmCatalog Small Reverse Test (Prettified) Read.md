
----
### CitmCatalog Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1238.19 | 0.146348 | 1474.97ms | 9739 | 640 | 77128.1 | 7501.15 | 0.0162293 | 4.16976 | 17.4749 | 3.49738 | 0.0028529 | 3.06435e-05 | 6.57793e-06 | 1(Win) | true |
| simdjson (ondemand) | 842.619 | 0.0376598 | 1830.17ms | 9739 | 2560 | 44112.6 | 11022.6 | 0.0257856 | 6.08551 | 29.7634 | 5.71814 | 0.00730949 | 2.45469e-05 | 4.17137e-06 | 2(Loss) | true |
