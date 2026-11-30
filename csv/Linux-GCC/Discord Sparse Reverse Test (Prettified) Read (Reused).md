
----
### Discord Sparse Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3240.39 | 0.0575947 | 3532.55ms | 83958 | 320 | 64810.4 | 24709.5 | 0.0330827 | 1.56274 | 8.15223 | 1.45992 | 0.00204291 | 1.76427e-05 | 1.2469e-05 | 1(Win) | true |
| simdjson (ondemand) | 2229.09 | 0.0255955 | 4641.05ms | 83958 | 640 | 54097.5 | 35919.9 | 0.0102127 | 2.26948 | 10.4596 | 1.76516 | 0.00630626 | 1.11291e-05 | 6.42062e-06 | 2(Loss) | true |
