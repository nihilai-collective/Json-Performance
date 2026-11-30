
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 18512.5 | 0.0905333 | 1442.64ms | 136037 | 320 | 12881.1 | 7007.98 | 0.14009 | 0.269436 | 0.919199 | 0.12512 | 3.21833e-05 | 1.10264e-06 | 1.83774e-07 | 1(Win) | true |
| Glaze | 8077.87 | 0.0309702 | 2351.87ms | 136076 | 2560 | 63372.1 | 16065.1 | 0.0615599 | 0.620975 | 3.76371 | 0.630104 | 6.40927e-05 | 3.17206e-06 | 1.28892e-06 | 2(Loss) | true |
| simdjson (reflection) | 599.967 | 0.133113 | 5724.97ms | 136037 | 1280 | 1.0605e+08 | 216237 | 0.0329749 | 8.28898 | 34.7292 | 7.11039 | 0.0265788 | 0.0348136 | 8.98767e-05 | 3(Loss) | true |
