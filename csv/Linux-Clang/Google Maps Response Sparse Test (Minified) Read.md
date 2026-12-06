
----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2347.04 | 0.116603 | 1209.81ms | 11812 | 40 | 1252.81 | 4799.57 | 0.00607656 | 2.21406 | 10.4444 | 1.86632 | 0.00305621 | 8.46597e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2034.55 | 0.023361 | 1274.32ms | 11812 | 4890 | 8180.92 | 5536.76 | 0.275958 | 2.53533 | 11.4792 | 1.84279 | 0.00375165 | 2.49478e-05 | 8.2409e-06 | 2(Loss) | true |
