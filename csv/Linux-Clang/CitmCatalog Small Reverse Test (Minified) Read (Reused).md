
----
### CitmCatalog Small Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 734.642 | 0.12647 | 1159.82ms | 3223 | 160 | 4479.83 | 4183.93 | 0.074896 | 6.94549 | 28.2529 | 5.72588 | 0.00801078 | 4.84797e-05 | 3.87837e-06 | 1(Win) | true |
| simdjson (ondemand) | 462.691 | 0.0314348 | 1407.74ms | 3223 | 4890 | 21323.9 | 6643.07 | 0.274709 | 11.1331 | 52.4957 | 10.034 | 0.0114941 | 7.93124e-05 | 1.7068e-05 | 2(Loss) | true |
