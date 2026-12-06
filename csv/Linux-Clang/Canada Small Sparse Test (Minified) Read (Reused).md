
----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7649.39 | 0.0993507 | 769.076ms | 4630 | 160 | 52.6225 | 577.237 | 0.0975419 | 0.720879 | 3.63002 | 0.496544 | 0.000431965 | 1.2149e-05 | 1.34989e-06 | 1(Win) | true |
| simdjson (ondemand) | 6762.6 | 0.0948452 | 775.304ms | 4630 | 160 | 61.36 | 652.931 | 0.157693 | 0.808543 | 4.06674 | 0.483801 | 0.000431965 | 1.75486e-05 | 6.74946e-06 | 2(Loss) | true |
