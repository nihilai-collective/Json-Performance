
----
### Marine IK Sparse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Sparse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4438.05 | 0.259402 | 5098.39ms | 1834197 | 30 | 3.13601e+07 | 394143 | 0.0594892 | 1.15521 | 5.7701 | 0.914949 | 0.0066901 | 0.0755089 | 5.27024e-07 | 1(Win) | true |
| simdjson (ondemand) | 4327.92 | 0.183599 | 5248.56ms | 1834197 | 160 | 8.81035e+07 | 404173 | 0.338065 | 1.17804 | 6.53603 | 0.877264 | 0.00383503 | 0.0754178 | 1.60833e-06 | 2(Loss) | true |
