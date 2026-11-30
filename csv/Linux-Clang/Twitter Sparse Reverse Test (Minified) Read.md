
----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5006.76 | 0.0323662 | 5773.05ms | 264040 | 4890 | 1.29574e+06 | 50293.6 | 0.0414675 | 1.00639 | 5.17623 | 0.872849 | 0.00179448 | 2.74715e-06 | 1.42198e-06 | 1(Win) | true |
| simdjson (ondemand) | 3957.78 | 0.0366393 | 7096.53ms | 264040 | 2560 | 1.39114e+06 | 63623.6 | 0.00766468 | 1.27459 | 6.37959 | 0.936478 | 0.00232675 | 6.54642e-06 | 4.36724e-06 | 2(Loss) | true |
