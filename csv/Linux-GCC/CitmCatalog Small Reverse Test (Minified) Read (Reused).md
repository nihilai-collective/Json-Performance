
----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 795.69 | 0.0853845 | 1128.82ms | 3223 | 80 | 870.323 | 3862.93 | 0.0718884 | 6.56026 | 27.668 | 5.54142 | 0.00698883 | 3.1027e-05 | 2.32702e-05 | 1(Win) | true |
| simdjson (ondemand) | 466.293 | 0.0693737 | 1403.85ms | 3223 | 640 | 13383.6 | 6591.75 | 0.0862853 | 10.9344 | 49.996 | 10.1036 | 0.0122217 | 3.78141e-05 | 1.45439e-06 | 2(Loss) | true |
