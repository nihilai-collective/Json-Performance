
----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 7062.29 | 0.162453 | 7429.87ms | 2090234 | 160 | 3.36416e+07 | 282260 | 0.170072 | 0.723638 | 3.65784 | 0.418405 | 0.00263057 | 0.0494754 | 0.000126155 | 1(Win) | true |
| Jsonifier (generic) | 6970.73 | 0.103737 | 7519.45ms | 2090234 | 320 | 2.81613e+07 | 285967 | 0.33925 | 0.729946 | 3.27973 | 0.436447 | 0.00561372 | 0.0504211 | 0.000157454 | 2(Loss) | true |
