
----
### Canada Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8933.4 | 0.12426 | 7195.06ms | 5212421 | 30 | 1.43426e+07 | 556446 | 0.0809247 | 0.56645 | 2.53189 | 0.327117 | 0.002163 | 0.0590664 | 2.68589e-06 | 1(Win) | true |
| simdjson (ondemand) | 7882.44 | 0.074165 | 8131.78ms | 5212421 | 640 | 1.40003e+08 | 630636 | 0.00628398 | 0.639533 | 2.85496 | 0.331075 | 0.00214187 | 0.0590959 | 9.939e-06 | 2(Loss) | true |
