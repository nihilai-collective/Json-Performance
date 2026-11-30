
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2160.83 | 0.0202316 | 3103.38ms | 53331 | 2560 | 58052.5 | 23537.4 | 0.164063 | 2.34171 | 8.4621 | 1.64303 | 0.00113792 | 3.03382e-05 | 1.76814e-05 | 1(Win) | true |
| simdjson (reflection) | 1757.13 | 0.049002 | 3631.99ms | 53331 | 1280 | 257506 | 28945.1 | 0.058382 | 2.85977 | 10.7883 | 1.88224 | 0.00204445 | 3.12758e-05 | 1.66414e-05 | 2(Loss) | true |
| simdjson (ondemand) | 1477.93 | 0.120658 | 4183.47ms | 53331 | 80 | 137927 | 34413.2 | 0.00486756 | 3.40561 | 11.0519 | 2.03758 | 0.00252152 | 1.38287e-05 | 7.73471e-06 | 3(Loss) | true |
| Jsonifier (two-stage) | 1460.78 | 0.146956 | 4247.54ms | 53331 | 320 | 837754 | 34817.4 | 0.0865556 | 3.45496 | 11.0446 | 1.9156 | 0.0124286 | 9.77972e-05 | 5.29711e-05 | 4(Loss) | true |
| Glaze | 1426.11 | 0.0572214 | 4298.7ms | 53331 | 2560 | 1.06613e+06 | 35663.7 | 0.00301326 | 3.53833 | 11.6651 | 2.2824 | 0.0222504 | 0.000138785 | 9.29045e-05 | 5(Loss) | true |
