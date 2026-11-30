
----
### CitmCatalog Small Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7866.88 | 0.0436672 | 831.088ms | 9739 | 2560 | 680.417 | 1180.62 | 0.0513101 | 0.675922 | 2.95379 | 0.391519 | 0.000552907 | 1.60437e-05 | 8.46307e-06 | 1(Win) | true |
| simdjson (ondemand) | 7449.86 | 0.0461614 | 838.15ms | 9739 | 2560 | 847.872 | 1246.71 | 0.00482495 | 0.707412 | 3.28945 | 0.36205 | 0.000397403 | 1.19526e-05 | 2.1258e-06 | 2(Loss) | true |
