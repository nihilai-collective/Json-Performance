
----
### CitmCatalog Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1338.46 | 0.0496494 | 1126.08ms | 5092 | 2560 | 8306.78 | 3628.13 | 0.178245 | 3.86759 | 16.4432 | 2.88865 | 0.00281531 | 3.95842e-05 | 7.05764e-06 | 1(Win) | true |
| simdjson (ondemand) | 1243.76 | 0.0707722 | 1148.59ms | 5092 | 1280 | 9773.2 | 3904.37 | 0.0823874 | 4.13993 | 17.0621 | 2.74745 | 0.00224663 | 6.52065e-05 | 2.68497e-05 | 2(Loss) | true |
