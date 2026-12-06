
----
### Discord Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 4337.76 | 0.0367097 | 2870.34ms | 83958 | 1280 | 58771.1 | 18458.5 | 0.155133 | 1.16963 | 6.06117 | 0.951059 | 0.00145839 | 5.24816e-06 | 1.99132e-06 | 1(Win) | true |
| simdjson (ondemand) | 3616.65 | 0.0593382 | 3226.13ms | 83958 | 640 | 110449 | 22138.9 | 0.0375258 | 1.41182 | 6.2346 | 0.938948 | 0.00254525 | 4.37347e-06 | 1.768e-06 | 2(Loss) | true |
