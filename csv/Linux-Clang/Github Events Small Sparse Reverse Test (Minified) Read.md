
----
### Github Events Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3089.8 | 0.097361 | 765.009ms | 1691 | 4890 | 1262.71 | 521.931 | 0.419565 | 1.78629 | 6.6576 | 1.20461 | 0.00243996 | 4.18431e-05 | 3.02334e-06 | 1(Win) | true |
| simdjson (ondemand) | 2545.18 | 0.0578178 | 780.201ms | 1691 | 2560 | 343.569 | 633.616 | 0.338988 | 2.13089 | 8.66943 | 1.43111 | 0.00106931 | 4.41215e-05 | 1.06261e-05 | 2(Loss) | true |
