
----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 941.541 | 0.0192575 | 1531.24ms | 7932 | 4890 | 11705.6 | 8034.22 | 0.0213789 | 5.49265 | 23.4203 | 4.5943 | 0.00518979 | 2.59104e-05 | 7.27039e-06 | 1(Win) | true |
| simdjson (ondemand) | 413.282 | 0.0836832 | 2582.99ms | 7932 | 160 | 37537.9 | 18303.6 | 0.151686 | 12.4826 | 55.5804 | 11.2002 | 0.0336075 | 2.67902e-05 | 7.87948e-07 | 2(Loss) | true |
