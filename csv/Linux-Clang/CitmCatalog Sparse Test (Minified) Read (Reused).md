
----
### CitmCatalog Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5435.8 | 0.0334494 | 9500.98ms | 500299 | 1280 | 1.10337e+06 | 87774.1 | 0.0278366 | 0.93775 | 4.93339 | 0.780609 | 0.000922184 | 4.60662e-06 | 3.6728e-06 | 1(Win) | true |
| simdjson (ondemand) | 4946.28 | 0.0307084 | 5312.09ms | 500299 | 1280 | 1.12312e+06 | 96460.9 | 0.0889639 | 1.02749 | 5.48386 | 0.716526 | 0.000940542 | 4.09693e-05 | 2.43136e-06 | 2(Loss) | true |
