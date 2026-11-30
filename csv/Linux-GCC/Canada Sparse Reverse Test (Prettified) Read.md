
----
### Canada Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8912.09 | 0.0718682 | 7206.76ms | 5212421 | 640 | 1.02843e+08 | 557776 | 0.0197761 | 0.566756 | 2.53192 | 0.327124 | 0.00210998 | 0.0590854 | 3.19219e-06 | 1(Win) | true |
| simdjson (ondemand) | 7866.88 | 0.13111 | 8149.15ms | 5212421 | 160 | 1.09816e+08 | 631884 | 0.0670382 | 0.642023 | 2.85499 | 0.331082 | 0.00215547 | 0.0591984 | 8.00851e-06 | 2(Loss) | true |
