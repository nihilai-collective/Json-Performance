
----
### CitmCatalog Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8659.88 | 0.048672 | 6903.95ms | 1151920 | 640 | 2.43983e+06 | 126856 | 0.167853 | 0.583508 | 2.80513 | 0.372662 | 0.00087236 | 0.00539016 | 9.00535e-06 | 1(Win) | true |
| simdjson (ondemand) | 8293.95 | 0.0444226 | 7186.04ms | 1151920 | 1280 | 4.4314e+06 | 132453 | 0.00545153 | 0.611325 | 3.06733 | 0.344839 | 0.00117948 | 0.0066808 | 1.62114e-05 | 2(Loss) | true |
