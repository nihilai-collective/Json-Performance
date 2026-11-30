
----
### Instruments Sparse Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3523.81 | 0.147266 | 3672.93ms | 108313 | 640 | 1.19267e+06 | 29313.5 | 0.054265 | 1.43692 | 7.63886 | 1.38934 | 0.000730753 | 3.3035e-06 | 1.61569e-06 | 1(Win) | true |
| simdjson (ondemand) | 2757.03 | 0.0506712 | 4497.99ms | 108313 | 160 | 57666 | 37466.1 | 0.00492136 | 1.83498 | 9.73288 | 1.57627 | 0.0030952 | 3.23138e-06 | 7.50141e-07 | 2(Loss) | true |
