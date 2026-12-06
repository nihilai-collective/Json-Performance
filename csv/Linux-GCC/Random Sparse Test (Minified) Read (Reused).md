
----
### Random Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2758.49 | 0.0470412 | 5210.65ms | 461466 | 80 | 450590 | 159539 | 0.0167094 | 1.8324 | 9.80082 | 1.66328 | 0.00266967 | 0.000515125 | 1.11059e-06 | 1(Win) | true |
| simdjson (ondemand) | 2239.69 | 0.072759 | 6252.41ms | 461466 | 640 | 1.30815e+07 | 196495 | 0.21327 | 2.24646 | 10.5412 | 1.64354 | 0.00453634 | 0.00296516 | 9.16576e-06 | 2(Loss) | true |
