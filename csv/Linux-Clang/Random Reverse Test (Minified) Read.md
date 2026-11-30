
----
### Random Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 833.755 | 0.039247 | 6100.69ms | 409725 | 640 | 2.16522e+07 | 468656 | 0.214537 | 6.04482 | 28.3094 | 5.78959 | 0.0135125 | 0.0189623 | 7.7041e-05 | 1(Win) | true |
| simdjson (ondemand) | 463.829 | 0.0792298 | 5349.58ms | 409725 | 160 | 7.128e+07 | 842432 | 0.0696097 | 10.8769 | 50.5602 | 9.27877 | 0.0309753 | 0.0472879 | 0.000239566 | 2(Loss) | true |
