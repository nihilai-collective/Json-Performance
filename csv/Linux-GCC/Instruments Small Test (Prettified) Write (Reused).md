
----
### Instruments Small Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 27090.7 | 0.175186 | 752.048ms | 9249 | 2560 | 832.886 | 325.593 | 0.285027 | 0.209433 | 0.666342 | 0.0780625 | 0.000108204 | 1.76117e-05 | 3.67438e-06 | 1(Win) | true |
| Glaze | 3798.38 | 0.225525 | 958.277ms | 9249 | 4890 | 134120 | 2322.19 | 0.268674 | 1.3669 | 3.52752 | 0.565359 | 0.000376142 | 1.43718e-05 | 5.46127e-06 | 2(Loss) | true |
| simdjson (reflection) | 502.553 | 0.0519176 | 2490.31ms | 9249 | 4890 | 406035 | 17551.4 | 0.0549768 | 10.1608 | 40.8212 | 8.29874 | 0.0158815 | 9.92756e-05 | 5.38609e-05 | 3(Loss) | true |
