
----
### Random Stream Test (Comma-Separated) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Stream%20Test%20%28Comma-Separated%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Stream%20Test%20%28Comma-Separated%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1395.41 | 0.141187 | 5381.9ms | 4506446 | 80 | 1.51266e+09 | 3.07986e+06 | 0.033764 | 3.63398 | 17.2219 | 3.15615 | 0.0155072 | 0.0806397 | 0.00357719 | 1(Win) | true |
| simdjson (ondemand) | 936.696 | 0.128156 | 7674.33ms | 4506446 | 40 | 1.38297e+09 | 4.58813e+06 | 0.173023 | 5.43799 | 21.2419 | 4.4308 | 0.013359 | 0.0899379 | 0.00757325 | 2(Loss) | true |
