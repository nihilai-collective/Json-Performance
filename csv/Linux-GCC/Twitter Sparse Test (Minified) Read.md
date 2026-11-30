
----
### Twitter Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7493.52 | 0.067843 | 4107.98ms | 264040 | 80 | 41578.4 | 33603.4 | 0.0184099 | 0.675254 | 3.40778 | 0.457722 | 0.00125881 | 1.51492e-06 | 6.15437e-07 | 1(Win) | true |
| simdjson (ondemand) | 6190.65 | 0.0160558 | 4806.61ms | 264040 | 1280 | 54593.7 | 40675.6 | 0.0336444 | 0.817014 | 3.98002 | 0.437684 | 0.00133729 | 2.63336e-06 | 1.3226e-06 | 2(Loss) | true |
