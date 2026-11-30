
----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1938.74 | 0.0276734 | 5422.69ms | 94653 | 4890 | 811824 | 46560.1 | 0.10388 | 2.60693 | 12.3343 | 2.42527 | 0.00639313 | 2.40876e-05 | 1.66079e-05 | 1(Win) | true |
| simdjson (ondemand) | 1574.04 | 0.0247754 | 6485.93ms | 94653 | 4890 | 987159 | 57348 | 0.00558888 | 3.20586 | 13.2006 | 2.50322 | 0.00895347 | 2.02094e-05 | 1.27125e-05 | 2(Loss) | true |
