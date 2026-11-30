
----
### Discord Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2223.36 | 0.0319117 | 3456.6ms | 56369 | 1280 | 76203.2 | 24178.6 | 0.0263635 | 2.27613 | 11.2802 | 2.10885 | 0.00305127 | 1.26954e-05 | 5.84874e-06 | 1(Win) | true |
| simdjson (ondemand) | 1532.72 | 0.027292 | 4544.68ms | 56369 | 1280 | 117283 | 35073.4 | 0.0381444 | 3.31096 | 15.0553 | 2.63732 | 0.0097504 | 2.13437e-05 | 1.44417e-05 | 2(Loss) | true |
