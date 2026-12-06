
----
### Google Maps Response Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1857.92 | 0.0590617 | 1336.92ms | 11812 | 2560 | 32828 | 6063.12 | 0.234034 | 2.7706 | 13.1173 | 2.4625 | 0.00687099 | 3.83283e-05 | 1.71304e-05 | 1(Win) | true |
| simdjson (ondemand) | 1663.28 | 0.0222596 | 1399.16ms | 11812 | 4890 | 11113.7 | 6772.64 | 0.15957 | 3.10498 | 13.721 | 2.39231 | 0.00697466 | 1.95115e-05 | 5.38429e-06 | 2(Loss) | true |
