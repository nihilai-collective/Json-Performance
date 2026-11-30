
----
### Random Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2186.19 | 0.125873 | 8328.26ms | 728486 | 320 | 5.12013e+07 | 317785 | 0.0117332 | 2.28926 | 10.8898 | 2.17591 | 0.00469563 | 0.0339901 | 6.29044e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1645.7 | 0.126259 | 5480.19ms | 728486 | 320 | 9.09111e+07 | 422154 | 0.141844 | 3.03564 | 13.2316 | 2.26739 | 0.0139126 | 0.0683072 | 0.000187911 | 2(Loss) | true |
| Glaze | 1521.8 | 0.103002 | 5935.43ms | 728486 | 320 | 7.0757e+07 | 456525 | 0.253833 | 3.30475 | 14.8046 | 2.94312 | 0.010053 | 0.0303928 | 0.000131862 | 3(Loss) | true |
| simdjson (ondemand) | 1222.54 | 0.117587 | 7347.76ms | 728486 | 640 | 2.85769e+08 | 568275 | 0.434124 | 4.08695 | 16.7 | 2.84359 | 0.00841788 | 0.0750478 | 0.000429881 | 4(Loss) | true |
