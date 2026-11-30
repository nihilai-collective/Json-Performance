
----
### Random Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2503.74 | 0.0588601 | 6356.09ms | 461466 | 320 | 3.42526e+06 | 175772 | 0.167861 | 2.00965 | 10.5691 | 1.88944 | 0.00651727 | 0.005907 | 1.99974e-05 | 1(Win) | true |
| simdjson (reflection) | 1555.85 | 0.102678 | 9083.72ms | 461466 | 640 | 5.39856e+07 | 282860 | 0.136936 | 3.20399 | 14.8649 | 2.35951 | 0.00377254 | 0.0265457 | 3.90637e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1502.53 | 0.0474389 | 9379.02ms | 461466 | 640 | 1.23562e+07 | 292899 | 0.251969 | 3.34483 | 15.4354 | 2.50014 | 0.0183225 | 0.027588 | 2.58991e-05 | 3(Loss) | true |
| Glaze | 1324.77 | 0.237325 | 5207.75ms | 461466 | 160 | 9.94507e+07 | 332200 | 0.0209613 | 3.78364 | 16.3022 | 3.0768 | 0.0215214 | 0.00558561 | 6.29922e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1292.11 | 0.0937271 | 5229.71ms | 461466 | 640 | 6.52214e+07 | 340596 | 0.0736634 | 3.85523 | 16.2022 | 2.66528 | 0.00355904 | 0.0275571 | 4.32386e-05 | 5(Loss) | true |
