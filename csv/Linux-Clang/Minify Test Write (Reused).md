
----
### Minify Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Minify%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12747.5 | 0.226874 | 4235.59ms | 466906 | 2560 | 1.60776e+07 | 34930.6 | 0.030064 | 0.391816 | 1.90347 | 0.102753 | 9.66502e-05 | 0.000889346 | 3.82003e-06 | 1(Win) | true |
| simdjson (ondemand) | 8943.31 | 0.128016 | 5798.57ms | 466906 | 320 | 1.29998e+06 | 49788.8 | 0.25672 | 0.565314 | 2.12607 | 0.0437391 | 6.38445e-05 | 7.88703e-05 | 2.14845e-06 | 2(Loss) | true |
| Glaze | 2638.86 | 0.068878 | 9050.71ms | 466906 | 640 | 8.64504e+06 | 168738 | 0.0799833 | 1.91176 | 7.74614 | 1.47669 | 0.00266993 | 0.00201991 | 4.00007e-05 | 3(Loss) | true |
