
----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3147.13 | 0.0995086 | 7187.39ms | 1834197 | 640 | 1.95778e+08 | 555816 | 0.306784 | 1.61369 | 8.57464 | 1.61618 | 0.00610597 | 0.113214 | 8.39093e-06 | 1(Win) | true |
| simdjson (ondemand) | 2434.39 | 0.0148294 | 9242.71ms | 1834197 | 160 | 1.81669e+06 | 718548 | 0.018158 | 2.07445 | 12.8396 | 2.27678 | 0.0033236 | 0.150407 | 1.63525e-05 | 2(Loss) | true |
