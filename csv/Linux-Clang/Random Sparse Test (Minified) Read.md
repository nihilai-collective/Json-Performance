
----
### Random Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2007.34 | 0.0410344 | 5771.6ms | 461466 | 320 | 2.5899e+06 | 219239 | 0.131768 | 2.51755 | 12.3884 | 2.26991 | 0.00249903 | 0.00106458 | 3.12862e-06 | 1(Win) | true |
| simdjson (ondemand) | 1712.99 | 0.166296 | 6709.34ms | 461466 | 160 | 2.92048e+07 | 256912 | 0.00502335 | 2.935 | 13.0214 | 2.13446 | 0.00750815 | 0.0064594 | 6.7719e-06 | 2(Loss) | true |
