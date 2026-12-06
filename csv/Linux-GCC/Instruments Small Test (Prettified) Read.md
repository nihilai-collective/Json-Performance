
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2438.67 | 0.0559329 | 1032.33ms | 7932 | 2560 | 7706.12 | 3101.92 | 0.0651609 | 2.1243 | 8.41843 | 1.58674 | 0.00114715 | 4.39773e-05 | 2.01419e-05 | 1(Win) | true |
| simdjson (ondemand) | 2366.14 | 0.0947136 | 1043.25ms | 7932 | 4890 | 44835 | 3196.99 | 0.0134551 | 2.1871 | 9.44176 | 1.45537 | 0.000359652 | 3.03706e-05 | 8.0954e-06 | 2(Loss) | true |
