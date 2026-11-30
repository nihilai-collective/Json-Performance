
----
### Instruments Small Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5278.9 | 0.0829875 | 803.089ms | 4669 | 2560 | 1254.37 | 843.492 | 0.128069 | 1.00854 | 4.68216 | 0.678946 | 0.000930422 | 1.97446e-05 | 1.67327e-06 | 1(Win) | true |
| simdjson (ondemand) | 4747.59 | 0.069342 | 807.705ms | 4669 | 160 | 67.6728 | 937.888 | 0.0399995 | 1.13026 | 5.27029 | 0.639537 | 0.00107089 | 1.07089e-05 | 1.33862e-06 | 2(Loss) | true |
