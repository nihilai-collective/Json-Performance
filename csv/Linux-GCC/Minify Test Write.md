
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12894.2 | 0.0153286 | 4171.84ms | 466906 | 4890 | 137020 | 34533 | 0.224636 | 0.39264 | 2.01051 | 0.0761824 | 6.22687e-06 | 6.4e-05 | 4.72063e-06 | 1(Win) | true |
| simdjson (ondemand) | 9496.17 | 0.0320668 | 5442.04ms | 466906 | 1280 | 289390 | 46890.1 | 0.0801918 | 0.540206 | 2.07168 | 0.0435892 | 7.91229e-05 | 0.000572643 | 1.14082e-05 | 2(Loss) | true |
| Glaze | 2450.23 | 0.0400184 | 9624.91ms | 466906 | 640 | 3.38491e+06 | 181729 | 0.140682 | 2.07658 | 8.75457 | 1.96145 | 0.00242472 | 0.000748471 | 2.78161e-05 | 3(Loss) | true |
