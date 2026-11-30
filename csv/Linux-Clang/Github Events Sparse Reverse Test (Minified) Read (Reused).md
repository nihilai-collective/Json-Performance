
----
### Github Events Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5970.67 | 0.0340383 | 1598.02ms | 53331 | 4890 | 41111 | 8518.37 | 0.0532589 | 0.854093 | 4.11059 | 0.676549 | 0.00155736 | 4.82383e-06 | 1.66035e-06 | 1(Win) | true |
| simdjson (ondemand) | 4267.42 | 0.0524693 | 1935.33ms | 53331 | 1280 | 50055.3 | 11918.3 | 0.103678 | 1.20278 | 5.73867 | 0.91084 | 0.00239372 | 4.65841e-06 | 1.66999e-06 | 2(Loss) | true |
