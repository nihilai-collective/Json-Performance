
----
### Random Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1980.54 | 0.162148 | 6839.71ms | 461466 | 40 | 5.19272e+06 | 222206 | 0.118357 | 2.56391 | 12.8674 | 2.32062 | 0.0043806 | 0.000445157 | 3.95479e-06 | 1(Win) | true |
| simdjson (ondemand) | 1446.1 | 0.0726706 | 8999.37ms | 461466 | 640 | 3.13028e+07 | 304329 | 0.0657994 | 3.48265 | 14.6187 | 2.35049 | 0.00866488 | 0.00388162 | 1.15833e-05 | 2(Loss) | true |
