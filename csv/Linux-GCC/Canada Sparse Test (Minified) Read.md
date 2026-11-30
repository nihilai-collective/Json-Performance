
----
### Canada Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7390.57 | 0.0725932 | 7108.54ms | 2090234 | 640 | 2.45361e+07 | 269722 | 0.103574 | 0.683497 | 3.18846 | 0.436419 | 0.00662686 | 0.0507022 | 4.5427e-06 | 1(Win) | true |
| simdjson (ondemand) | 6984.82 | 0.0792563 | 7510.92ms | 2090234 | 320 | 1.63718e+07 | 285391 | 0.018248 | 0.723561 | 3.66627 | 0.418406 | 0.00288715 | 0.0508298 | 1.95403e-06 | 2(Loss) | true |
