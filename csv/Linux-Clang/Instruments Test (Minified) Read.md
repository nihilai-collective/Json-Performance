
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2395.66 | 0.206615 | 5061.54ms | 108313 | 320 | 2.53972e+06 | 43117.7 | 0.0251918 | 2.10666 | 8.53574 | 1.73038 | 0.002878 | 2.77841e-05 | 1.83784e-05 | 1(Win) | true |
| Glaze | 2276.95 | 0.167284 | 5288.1ms | 108313 | 1280 | 7.3718e+06 | 45365.7 | 0.123832 | 2.21351 | 10.5408 | 1.88343 | 0.00300105 | 3.04528e-05 | 1.65824e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1953.94 | 0.153037 | 6077.36ms | 108313 | 320 | 2.09452e+06 | 52865.2 | 0.139653 | 2.58782 | 12.0716 | 2.10546 | 0.00299684 | 2.38025e-05 | 1.32429e-05 | 3(Loss) | true |
| simdjson (ondemand) | 706.338 | 0.0595896 | 7865.88ms | 108313 | 2560 | 1.94409e+07 | 146241 | 0.309505 | 7.06716 | 30.9414 | 4.41567 | 0.00416598 | 7.05637e-05 | 3.21154e-05 | 4(Loss) | true |
