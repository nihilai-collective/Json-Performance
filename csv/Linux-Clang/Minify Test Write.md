
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12738.8 | 0.0877856 | 4247.89ms | 466906 | 1280 | 1.2052e+06 | 34954.4 | 0.00933223 | 0.392211 | 1.90461 | 0.103008 | 9.24219e-05 | 0.000894044 | 1.77866e-06 | 1(Win) | true |
| simdjson (ondemand) | 8493.55 | 0.0447807 | 5987.67ms | 466906 | 4890 | 2.69508e+06 | 52425.2 | 0.0930676 | 0.591608 | 2.12712 | 0.0439747 | 6.57288e-05 | 0.00168257 | 2.58851e-06 | 2(Loss) | true |
| Glaze | 2599.58 | 0.13699 | 9091.8ms | 466906 | 320 | 1.76189e+07 | 171288 | 0.0197952 | 1.92414 | 7.74727 | 1.47693 | 0.00281412 | 0.00192033 | 8.90838e-06 | 3(Loss) | true |
