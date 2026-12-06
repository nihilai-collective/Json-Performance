
----
### Random Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2200.01 | 0.0226175 | 5295.92ms | 461466 | 1280 | 2.62018e+06 | 200039 | 0.0156773 | 2.30014 | 11.9797 | 2.15832 | 0.00314352 | 0.000699506 | 1.38553e-05 | 1(Win) | true |
| simdjson (ondemand) | 1843.16 | 0.0287439 | 6280.92ms | 461466 | 320 | 1.50729e+06 | 238769 | 0.0894692 | 2.74058 | 12.7078 | 2.13496 | 0.00598678 | 0.00529969 | 4.55071e-06 | 2(Loss) | true |
