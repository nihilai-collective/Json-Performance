
----
### Random Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2434.91 | 0.0651619 | 8609.12ms | 409725 | 80 | 874779 | 160476 | 0.0634272 | 2.07517 | 9.61078 | 1.76249 | 0.0057563 | 9.55824e-05 | 5.01556e-05 | 1(Win) | true |
| simdjson (ondemand) | 1971.81 | 0.0203492 | 5247.83ms | 409725 | 1280 | 2.08141e+06 | 198165 | 0.0369198 | 2.56299 | 11.0339 | 1.80059 | 0.00777581 | 0.000578841 | 6.94635e-06 | 2(Loss) | true |
