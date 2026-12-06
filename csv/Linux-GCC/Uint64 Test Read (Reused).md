
----
### Uint64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 810.809 | 0.111838 | 853.402ms | 1213 | 160 | 407.368 | 1426.73 | 0.191941 | 6.53202 | 33.3223 | 6.31575 | 0.0022465 | 0.000133965 | 2.06101e-05 | 1(Win) | true |
| simdjson (ondemand) | 382.48 | 0.0380696 | 1012.98ms | 1213 | 4890 | 6482.91 | 3024.49 | 0.155594 | 13.7032 | 57.2607 | 11.4947 | 0.00661376 | 0.000170107 | 2.68057e-05 | 2(Loss) | true |
