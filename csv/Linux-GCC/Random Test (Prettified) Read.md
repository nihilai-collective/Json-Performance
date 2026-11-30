
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2160.67 | 0.121228 | 8331.8ms | 728486 | 30 | 4.55822e+06 | 321539 | 0.0215676 | 2.33832 | 10.7586 | 2.0437 | 0.00577398 | 0.0393308 | 5.70132e-05 | 1(Win) | true |
| simdjson (reflection) | 1776.12 | 0.120668 | 5084.69ms | 728486 | 320 | 7.1291e+07 | 391156 | 0.24147 | 2.81252 | 12.2581 | 2.04252 | 0.00727599 | 0.0607786 | 5.06616e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1680.83 | 0.0968381 | 5391.26ms | 728486 | 160 | 2.56334e+07 | 413330 | 0.17254 | 3.00017 | 13.187 | 2.23765 | 0.0159152 | 0.0750112 | 0.000117487 | 3(Loss) | true |
| simdjson (ondemand) | 1480.64 | 0.0792098 | 6081.23ms | 728486 | 640 | 8.84057e+07 | 469214 | 0.0679102 | 3.38705 | 13.3488 | 2.28163 | 0.00855372 | 0.0787699 | 0.000291735 | 4(Loss) | true |
| Glaze | 1463.03 | 0.0499072 | 6140.16ms | 728486 | 640 | 3.59451e+07 | 474861 | 0.0499609 | 3.45129 | 15.1924 | 2.97971 | 0.0144732 | 0.032038 | 0.000261381 | 5(Loss) | true |
