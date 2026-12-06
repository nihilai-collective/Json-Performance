
----
### Random Sparse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3675.65 | 0.0623003 | 5978.56ms | 728486 | 320 | 4.43716e+06 | 189011 | 0.0621699 | 1.3694 | 6.91962 | 1.10534 | 0.00370267 | 0.00274527 | 1.32552e-06 | 1(Win) | true |
| simdjson (ondemand) | 3281.56 | 0.0814751 | 6687.5ms | 728486 | 40 | 1.19012e+06 | 211710 | 0.0852127 | 1.53922 | 7.13553 | 1.04114 | 0.00374664 | 0.010187 | 2.97192e-05 | 2(Loss) | true |
