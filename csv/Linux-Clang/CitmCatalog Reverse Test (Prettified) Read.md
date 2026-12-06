
----
### CitmCatalog Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1453.48 | 0.0886259 | 9645.3ms | 1151920 | 80 | 3.58956e+07 | 755814 | 0.0762657 | 3.47956 | 16.1927 | 3.31899 | 0.0099079 | 0.0427043 | 6.96663e-06 | 1(Win) | true |
| simdjson (ondemand) | 921.045 | 0.0411577 | 7550.18ms | 1151920 | 320 | 7.71144e+07 | 1.19273e+06 | 0.0666293 | 5.4935 | 29.1194 | 5.7 | 0.013418 | 0.0807513 | 2.74623e-05 | 2(Loss) | true |
