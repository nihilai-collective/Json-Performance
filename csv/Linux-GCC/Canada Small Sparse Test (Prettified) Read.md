
----
### Canada Small Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12915.8 | 0.224773 | 797.25ms | 11579 | 30 | 110.792 | 854.967 | 0.0312 | 0.418427 | 2.10044 | 0.223681 | 0.000198635 | 5.75755e-06 | 0 | 1(Win) | true |
| simdjson (ondemand) | 10570.6 | 0.303776 | 819.327ms | 11579 | 320 | 3222.58 | 1044.66 | 0.156396 | 0.50524 | 2.45038 | 0.232058 | 0.000259899 | 7.01701e-06 | 2.96874e-06 | 2(Loss) | true |
