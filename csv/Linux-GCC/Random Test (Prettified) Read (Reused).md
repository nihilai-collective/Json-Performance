
----
### Random Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3143.73 | 0.0565423 | 7511.24ms | 728486 | 320 | 4.99631e+06 | 220992 | 0.0459831 | 1.59912 | 8.09843 | 1.45629 | 0.00442871 | 0.00821336 | 1.88876e-05 | 1(Win) | true |
| simdjson (reflection) | 2304.99 | 0.0743718 | 9541.68ms | 728486 | 1280 | 6.43178e+07 | 301406 | 0.129969 | 2.15869 | 9.97912 | 1.51776 | 0.00315129 | 0.0296123 | 2.01563e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2205.22 | 0.0334008 | 9983.48ms | 728486 | 1280 | 1.4173e+07 | 315043 | 0.138802 | 2.28194 | 10.5291 | 1.65078 | 0.0141497 | 0.0363022 | 0.000103181 | 3(Loss) | true |
| simdjson (ondemand) | 1930.15 | 0.131489 | 5486.56ms | 728486 | 320 | 7.1679e+07 | 359941 | 0.0225018 | 2.57826 | 10.8264 | 1.7116 | 0.00324701 | 0.0321284 | 2.02475e-05 | 4(Loss) | true |
| Glaze | 1799.28 | 0.0930904 | 5868.93ms | 728486 | 160 | 2.06717e+07 | 386121 | 0.0971435 | 2.80198 | 12.7665 | 2.43583 | 0.0128386 | 0.0106572 | 2.43227e-05 | 5(Loss) | true |
