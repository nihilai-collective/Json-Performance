
----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1021.58 | 0.0334313 | 9146.97ms | 183677 | 2560 | 8.41226e+06 | 171468 | 0.0670371 | 4.96898 | 23.0269 | 4.53469 | 0.00514025 | 1.94635e-05 | 9.00443e-06 | 1(Win) | true |
| simdjson (ondemand) | 424.059 | 0.0862643 | 5349.49ms | 183677 | 160 | 2.03161e+07 | 413075 | 0.159283 | 11.9979 | 53.2649 | 10.717 | 0.0517845 | 9.25538e-06 | 4.0152e-06 | 2(Loss) | true |
