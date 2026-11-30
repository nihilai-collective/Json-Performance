
----
### CitmCatalog Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5171.24 | 0.0441484 | 804.335ms | 5092 | 4890 | 840.48 | 939.061 | 0.0652432 | 1.03649 | 4.52003 | 0.689513 | 0.000999965 | 8.7149e-06 | 8.03217e-07 | 1(Win) | true |
| simdjson (ondemand) | 4655.3 | 0.0672485 | 816.071ms | 5092 | 4890 | 2406.33 | 1043.14 | 0.211052 | 1.14284 | 5.1738 | 0.638256 | 0.00127338 | 1.70684e-05 | 3.97592e-06 | 2(Loss) | true |
