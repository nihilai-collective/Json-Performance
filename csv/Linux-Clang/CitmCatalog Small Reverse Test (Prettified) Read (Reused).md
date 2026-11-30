
----
### CitmCatalog Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1325.3 | 0.0665665 | 1463.69ms | 9739 | 160 | 3482.01 | 7008.08 | 0.0140037 | 3.91116 | 16.5954 | 3.28483 | 0.00336854 | 1.98942e-05 | 9.62624e-06 | 1(Win) | true |
| simdjson (ondemand) | 887.268 | 0.128613 | 1817.85ms | 9739 | 30 | 5437.61 | 10467.9 | 0.0551194 | 5.82993 | 28.9446 | 5.51864 | 0.0079577 | 8.2144e-05 | 3.0804e-05 | 2(Loss) | true |
