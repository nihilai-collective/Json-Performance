
----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6098.28 | 0.024574 | 1556.08ms | 53331 | 4890 | 20540.3 | 8340.13 | 0.0454349 | 0.848633 | 4.18175 | 0.690574 | 0.00168634 | 4.20264e-06 | 5.82848e-07 | 1(Win) | true |
| simdjson (ondemand) | 4139.72 | 0.0497819 | 1956.22ms | 53331 | 640 | 23940.9 | 12286 | 0.0711689 | 1.24795 | 5.85388 | 0.957473 | 0.00245609 | 2.84192e-06 | 2.34385e-07 | 2(Loss) | true |
