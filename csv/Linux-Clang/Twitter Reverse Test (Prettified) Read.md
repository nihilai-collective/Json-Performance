
----
### Twitter Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1147.96 | 0.190766 | 6766.67ms | 631514 | 80 | 8.01312e+07 | 524633 | 0.185238 | 4.45541 | 16.5994 | 3.15341 | 0.0219008 | 0.00937232 | 1.69632e-05 | 1(Win) | true |
| simdjson (ondemand) | 561.935 | 0.139024 | 6795.43ms | 631514 | 160 | 3.55215e+08 | 1.07176e+06 | 0.22095 | 8.94777 | 38.3427 | 6.92492 | 0.0400014 | 0.00876789 | 2.04172e-05 | 2(Loss) | true |
