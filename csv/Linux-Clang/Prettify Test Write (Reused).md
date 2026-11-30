
----
### Prettify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Prettify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 4576.68 | 0.0987421 | 7849.92ms | 699405 | 1280 | 2.65076e+07 | 145740 | 0.179515 | 1.08748 | 4.23832 | 0.71591 | 0.00396693 | 0.000382512 | 4.60548e-06 | 1(Win) | true |
| Glaze | 3496.88 | 0.140195 | 5070.06ms | 699405 | 320 | 2.28827e+07 | 190743 | 0.0689575 | 1.4333 | 5.22079 | 1.16228 | 0.00253308 | 0.0009951 | 4.69149e-06 | 2(Loss) | true |
| simdjson (ondemand) | 2229.31 | 0.353937 | 8603.47ms | 767297 | 80 | 1.07976e+08 | 328242 | 0.0514751 | 2.22752 | 8.64834 | 1.18031 | 0.00348336 | 0.0958646 | 9.48134e-06 | 3(Loss) | true |
