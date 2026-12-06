
----
### Random Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2067.9 | 0.177558 | 956.12ms | 5094 | 40 | 695.987 | 2349.25 | 0.135321 | 2.53635 | 10.4702 | 1.83942 | 0.00283176 | 1.96309e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 1904.07 | 0.0665655 | 970.852ms | 5094 | 640 | 1845.99 | 2551.38 | 0.000796143 | 2.74125 | 11.1904 | 1.71241 | 0.00213517 | 2.39252e-05 | 2.7606e-06 | 2(Loss) | true |
