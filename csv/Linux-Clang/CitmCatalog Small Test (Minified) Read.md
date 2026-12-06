
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1131.73 | 0.0671245 | 990.466ms | 3223 | 2560 | 8508.23 | 2715.93 | 0.0039698 | 4.60265 | 17.8902 | 3.28266 | 0.00180441 | 9.21114e-05 | 3.0421e-05 | 1(Win) | true |
| simdjson (ondemand) | 1081.07 | 0.0710755 | 1008.88ms | 3223 | 320 | 1306.77 | 2843.18 | 0.0271409 | 4.83419 | 18.6668 | 3.15079 | 0.00317251 | 6.01148e-05 | 3.00574e-05 | 2(Loss) | true |
