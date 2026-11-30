
----
### Google Maps Response Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15023.5 | 0.0240661 | 875.511ms | 25388 | 1280 | 192.549 | 1611.61 | 0.0482109 | 0.351436 | 1.90941 | 0.118914 | 4.74818e-05 | 4.67741e-06 | 5.23131e-07 | 1(Win) | true |
| simdjson (stage-1) | 13762.9 | 0.0183387 | 888.938ms | 25388 | 320 | 33.3062 | 1759.22 | 0.00106583 | 0.38297 | 1.77726 | 0.0767686 | 7.87774e-05 | 6.76993e-06 | 1.2309e-07 | 2(Loss) | true |
