
----
### Instruments Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 651.958 | 0.0294642 | 8465.81ms | 108313 | 1280 | 2.78947e+06 | 158439 | 0.0886044 | 7.78369 | 36.8102 | 7.30462 | 0.0108598 | 2.7171e-05 | 1.07256e-05 | 1(Win) | true |
| simdjson (ondemand) | 243.232 | 0.070797 | 5482.18ms | 108313 | 640 | 5.78535e+07 | 424678 | 0.0455906 | 20.8749 | 99.8967 | 18.0655 | 0.0693765 | 5.53517e-05 | 2.58943e-05 | 2(Loss) | true |
