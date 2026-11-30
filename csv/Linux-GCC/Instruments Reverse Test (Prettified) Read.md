
----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1003.51 | 0.0939851 | 9328.56ms | 183677 | 80 | 2.15314e+06 | 174555 | 0.0321134 | 5.04383 | 23.0623 | 4.54195 | 0.0051187 | 1.68094e-05 | 8.779e-06 | 1(Win) | true |
| simdjson (ondemand) | 425.468 | 0.0325432 | 5335.88ms | 183677 | 640 | 1.14888e+07 | 411706 | 0.207392 | 11.9191 | 53.2818 | 10.7162 | 0.0491368 | 5.8365e-05 | 4.79102e-05 | 2(Loss) | true |
