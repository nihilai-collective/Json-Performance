
----
### Twitter Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5147.89 | 0.0433456 | 5690.3ms | 264040 | 2560 | 1.15083e+06 | 48914.8 | 0.0370704 | 0.978779 | 5.09652 | 0.855272 | 0.00176376 | 2.91149e-06 | 1.22348e-06 | 1(Win) | true |
| simdjson (ondemand) | 4044.36 | 0.0964812 | 7036.38ms | 264040 | 80 | 288679 | 62261.6 | 0.0132724 | 1.25017 | 6.29995 | 0.918939 | 0.00224824 | 4.82881e-06 | 4.02401e-06 | 2(Loss) | true |
