
----
### Random Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2839.83 | 0.021469 | 8414.38ms | 409725 | 1280 | 1.11695e+06 | 137594 | 0.0842928 | 1.78061 | 8.58913 | 1.52795 | 0.00436533 | 2.39948e-05 | 6.09403e-06 | 1(Win) | true |
| simdjson (ondemand) | 2237.1 | 0.0186499 | 5158.82ms | 409725 | 1280 | 1.35824e+06 | 174666 | 0.0634833 | 2.25885 | 10.0199 | 1.56535 | 0.006426 | 0.000243141 | 1.60092e-05 | 2(Loss) | true |
