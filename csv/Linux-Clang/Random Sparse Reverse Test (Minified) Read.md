
----
### Random Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1668.26 | 0.0260919 | 6906.91ms | 461466 | 640 | 3.03211e+06 | 263801 | 0.0784528 | 3.03122 | 15.0649 | 2.82922 | 0.00468355 | 0.00171744 | 8.14321e-06 | 1(Win) | true |
| simdjson (ondemand) | 1376.91 | 0.144317 | 8365.6ms | 461466 | 80 | 1.70212e+07 | 319619 | 0.102437 | 3.67297 | 16.8156 | 2.85804 | 0.00992232 | 0.00606716 | 7.01568e-06 | 2(Loss) | true |
