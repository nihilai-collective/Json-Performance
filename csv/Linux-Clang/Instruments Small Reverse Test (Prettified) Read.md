
----
### Instruments Small Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 953.713 | 0.0930207 | 1512.1ms | 7932 | 80 | 4354.91 | 7931.68 | 0.016708 | 5.42971 | 23.27 | 4.63805 | 0.0048443 | 9.14019e-05 | 7.24912e-05 | 1(Win) | true |
| simdjson (ondemand) | 406.907 | 0.0229667 | 2573.78ms | 7932 | 4890 | 89141.8 | 18590.4 | 0.0868003 | 12.6223 | 61.189 | 10.9811 | 0.0249421 | 4.46794e-05 | 8.63681e-06 | 2(Loss) | true |
