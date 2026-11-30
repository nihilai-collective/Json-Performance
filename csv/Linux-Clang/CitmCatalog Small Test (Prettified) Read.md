
----
### CitmCatalog Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2089.59 | 0.0271437 | 1167.53ms | 9739 | 4890 | 7117.94 | 4444.82 | 0.106244 | 2.48377 | 10.2364 | 1.77452 | 0.00139189 | 2.92291e-05 | 1.10659e-05 | 1(Win) | true |
| simdjson (ondemand) | 2022.84 | 0.0590088 | 1191ms | 9739 | 1280 | 9396.17 | 4591.49 | 0.0469158 | 2.56604 | 10.3176 | 1.65951 | 0.00179826 | 6.12069e-05 | 3.75424e-05 | 2(Loss) | true |
