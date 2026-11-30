
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 773.623 | 0.136691 | 7421.45ms | 461466 | 160 | 9.67435e+07 | 568867 | 0.88715 | 3.20008 | 1(Win) | true |
| Jsonifier (two-stage) | 650.137 | 0.365013 | 9005.52ms | 461466 | 30 | 1.8315e+08 | 676917 | 0.0880671 | 3.8079 | 2(Loss) | true |
| Glaze | 583.529 | 0.335989 | 9831.36ms | 461466 | 320 | 2.05473e+09 | 754184 | 0.0411285 | 4.24258 | 3(Loss) | true |
| simdjson (ondemand) | 453.091 | 0.132807 | 6006.56ms | 461466 | 160 | 2.66237e+08 | 971302 | 1.46489 | 5.46403 | 4(Loss) | true |
