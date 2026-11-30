
----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4373.14 | 0.249596 | 5199.67ms | 1834197 | 640 | 6.37911e+08 | 399993 | 0.0867715 | 1.15558 | 6.02462 | 0.923066 | 0.00576825 | 0.0755165 | 4.07024e-06 | 1(Win) | true |
| simdjson (ondemand) | 4327.97 | 0.0283293 | 5242.21ms | 1834197 | 160 | 2.09756e+06 | 404168 | 0.19005 | 1.16636 | 6.37296 | 0.867787 | 0.00325822 | 0.0754491 | 2.70214e-06 | 2(Loss) | true |
