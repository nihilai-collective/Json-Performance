
----
### Instruments Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5553.65 | 0.0245801 | 3909.42ms | 183677 | 4890 | 293921 | 31541.1 | 0.210499 | 0.914923 | 5.11288 | 0.853439 | 0.000465147 | 9.53038e-06 | 7.50406e-06 | 1(Win) | true |
| simdjson (ondemand) | 4241.73 | 0.0150927 | 4894.98ms | 183677 | 4890 | 189962 | 41296.3 | 0.0247505 | 1.19432 | 6.30666 | 0.948709 | 0.00190275 | 6.15466e-06 | 4.19403e-06 | 2(Loss) | true |
