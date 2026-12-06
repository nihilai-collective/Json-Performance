
----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8947.26 | 0.0771795 | 6698.4ms | 1151920 | 160 | 1.43678e+06 | 122781 | 0.0598013 | 0.571505 | 2.8072 | 0.372419 | 0.000589255 | 0.00840213 | 3.34225e-06 | 1(Win) | true |
| simdjson (ondemand) | 8263.78 | 0.0417531 | 7173.53ms | 1151920 | 80 | 246465 | 132936 | 0.11921 | 0.611491 | 3.06609 | 0.344285 | 0.00110461 | 0.00925923 | 2.90819e-06 | 2(Loss) | true |
