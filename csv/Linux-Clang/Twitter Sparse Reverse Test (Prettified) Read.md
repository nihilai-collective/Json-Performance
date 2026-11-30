
----
### Twitter Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5926.76 | 0.0448175 | 6538.96ms | 360584 | 2560 | 1.73106e+06 | 58021.5 | 0.237412 | 0.848101 | 4.32902 | 0.670917 | 0.00135859 | 3.1741e-06 | 1.94996e-06 | 1(Win) | true |
| simdjson (ondemand) | 4996.49 | 0.0503121 | 7715.91ms | 360584 | 1280 | 1.53476e+06 | 68824.3 | 0.320404 | 1.01272 | 5.03338 | 0.704337 | 0.00178436 | 5.2909e-06 | 3.64426e-06 | 2(Loss) | true |
