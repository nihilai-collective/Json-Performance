
----
### Random Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2461.95 | 0.0445904 | 943.017ms | 5094 | 4890 | 3785.73 | 1973.24 | 0.0111299 | 2.13756 | 8.91794 | 1.48861 | 0.00194138 | 7.42282e-05 | 3.48459e-05 | 1(Win) | true |
| simdjson (ondemand) | 1938.28 | 0.140785 | 999.842ms | 5094 | 40 | 498.028 | 2506.35 | 0.029933 | 2.7015 | 9.66451 | 1.36749 | 0.00219867 | 1.96309e-05 | 4.90773e-06 | 2(Loss) | true |
