
----
### Marine IK Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3083.99 | 0.23854 | 7283.42ms | 1834197 | 320 | 5.85787e+08 | 567196 | 0.446364 | 1.63597 | 8.47945 | 1.62435 | 0.0060063 | 0.113221 | 1.15071e-05 | 1(Win) | true |
| simdjson (ondemand) | 2317.59 | 0.0928937 | 9709.31ms | 1834197 | 640 | 3.1461e+08 | 754762 | 0.0285237 | 2.18475 | 12.6838 | 2.27011 | 0.00326108 | 0.150734 | 1.1111e-05 | 2(Loss) | true |
