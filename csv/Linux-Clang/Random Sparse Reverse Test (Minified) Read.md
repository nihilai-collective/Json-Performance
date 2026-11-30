
----
### Random Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1835.48 | 0.0567983 | 5625.08ms | 409725 | 80 | 1.16963e+06 | 212884 | 7.04609e-05 | 2.75294 | 12.6183 | 2.3965 | 0.00869068 | 2.46202e-05 | 3.84404e-06 | 1(Win) | true |
| simdjson (ondemand) | 1474.15 | 0.0864098 | 6980.04ms | 409725 | 80 | 4.19678e+06 | 265063 | 0.108431 | 3.42716 | 15.3145 | 2.61336 | 0.00970422 | 0.000591433 | 4.78675e-05 | 2(Loss) | true |
