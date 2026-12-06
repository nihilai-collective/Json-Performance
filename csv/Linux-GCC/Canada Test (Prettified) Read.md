
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1814.69 | 0.0281601 | 8831.26ms | 5373214 | 160 | 1.0117e+08 | 2.82378e+06 | 0.0752732 | 1.3643 | 1(Win) | true |
| Jsonifier (two-stage) | 1762.64 | 0.171294 | 9043.25ms | 5373214 | 40 | 9.91945e+08 | 2.90718e+06 | 0.131448 | 1.40459 | 2(Loss) | true |
| simdjson (reflection) | 1669.48 | 0.183056 | 9526.26ms | 5373214 | 160 | 5.05123e+09 | 3.0694e+06 | 0.275525 | 1.48297 | 3(Loss) | true |
| simdjson (ondemand) | 1645.98 | 0.170768 | 9714.58ms | 5373214 | 160 | 4.52226e+09 | 3.11323e+06 | 0.30328 | 1.50415 | 4(Loss) | true |
| Glaze | 1599.81 | 0.0822033 | 10039.5ms | 5373214 | 40 | 2.77312e+08 | 3.20306e+06 | 0.227647 | 1.54755 | 5(Loss) | true |
