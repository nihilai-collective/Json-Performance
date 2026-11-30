
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2372.83 | 0.0283428 | 1154.54ms | 9739 | 4890 | 6018.53 | 3914.24 | 0.0650589 | 2.18779 | 9.3563 | 1.55991 | 0.00126922 | 2.26988e-05 | 5.27048e-06 | 1(Win) | true |
| simdjson (ondemand) | 2262.04 | 0.0303691 | 1170.98ms | 9739 | 4890 | 7603.26 | 4105.95 | 0.133576 | 2.28229 | 9.49872 | 1.45949 | 0.00166461 | 2.60375e-05 | 8.31519e-06 | 2(Loss) | true |
