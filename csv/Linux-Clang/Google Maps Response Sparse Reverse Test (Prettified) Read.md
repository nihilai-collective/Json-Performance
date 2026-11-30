
----
### Google Maps Response Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3311.97 | 0.0360283 | 1468.05ms | 25388 | 2560 | 17758.7 | 7310.42 | 0.0468877 | 1.53434 | 7.22633 | 1.28427 | 0.00371172 | 9.89333e-06 | 2.29254e-06 | 1(Win) | true |
| simdjson (ondemand) | 3202.88 | 0.121748 | 1482.7ms | 25388 | 80 | 6776.22 | 7559.4 | 0.0158768 | 1.58759 | 7.32462 | 1.13794 | 0.00317227 | 2.11714e-05 | 1.67402e-05 | 2(Loss) | true |
