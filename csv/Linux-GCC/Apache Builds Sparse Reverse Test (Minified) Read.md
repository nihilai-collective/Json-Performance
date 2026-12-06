
----
### Apache Builds Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1899.61 | 0.0415246 | 5471.02ms | 94653 | 640 | 249191 | 47519.3 | 0.150934 | 2.66446 | 12.6091 | 2.42516 | 0.00705488 | 1.57648e-05 | 1.09941e-05 | 1(Win) | true |
| simdjson (ondemand) | 1533.56 | 0.130617 | 6498.47ms | 94653 | 30 | 177332 | 58861.8 | 0.0697599 | 3.29874 | 13.2466 | 2.52254 | 0.0109435 | 6.26851e-05 | 5.88113e-05 | 2(Loss) | true |
