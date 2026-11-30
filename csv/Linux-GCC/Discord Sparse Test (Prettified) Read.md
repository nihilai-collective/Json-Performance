
----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3494.86 | 0.0517426 | 3034.95ms | 83958 | 2560 | 359751 | 22910.4 | 0.154453 | 1.4497 | 6.92394 | 1.16931 | 0.00268236 | 1.46185e-05 | 8.35146e-06 | 1(Win) | true |
| simdjson (ondemand) | 3050.62 | 0.158804 | 3374.91ms | 83958 | 4890 | 8.49536e+06 | 26246.7 | 0.0428514 | 1.65966 | 7.26034 | 1.15608 | 0.00270221 | 2.27862e-05 | 1.12409e-05 | 2(Loss) | true |
