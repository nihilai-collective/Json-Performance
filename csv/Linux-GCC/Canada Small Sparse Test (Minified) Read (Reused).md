
----
### Canada Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8044.11 | 0.134413 | 766.882ms | 4630 | 80 | 43.5492 | 548.913 | 0.00683122 | 0.690999 | 3.47819 | 0.485316 | 0.000526458 | 1.34989e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 6685.77 | 0.0555529 | 777.342ms | 4630 | 4890 | 658.236 | 660.435 | 0.29401 | 0.810896 | 4.08186 | 0.486609 | 0.00043223 | 1.84623e-05 | 5.6977e-06 | 2(Loss) | true |
