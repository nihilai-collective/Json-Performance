
----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 12561.9 | 0.0901776 | 5317ms | 5373214 | 320 | 4.33018e+07 | 407924 | 0.0722131 | 0.405601 | 1.92229 | 0.19373 | 0.000994204 | 0.0391684 | 6.81622e-07 | 1(Win) | true |
| simdjson (ondemand) | 10790 | 0.128283 | 6195.56ms | 5373214 | 30 | 1.1135e+07 | 474913 | 0.0123126 | 0.476763 | 2.23818 | 0.197936 | 0.00103973 | 0.0392532 | 9.39227e-06 | 2(Loss) | true |
