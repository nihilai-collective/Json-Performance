
----
### Instruments Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1004.45 | 0.0394453 | 9313.21ms | 183677 | 640 | 3.02844e+06 | 174391 | 0.012061 | 5.05411 | 22.937 | 4.59258 | 0.00515025 | 2.16923e-05 | 1.38235e-05 | 1(Win) | true |
| simdjson (ondemand) | 425.531 | 0.227483 | 5386.82ms | 183677 | 40 | 3.50756e+07 | 411646 | 0.0161147 | 12.0437 | 58.6026 | 10.5192 | 0.0359901 | 8.6565e-05 | 5.48517e-05 | 2(Loss) | true |
