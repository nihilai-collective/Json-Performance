
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2896.07 | 1.1403 | 263.924ms | 7932 | 320 | 283879 | 2612 | 1.24017 | 1(Win) | true |
| Jsonifier (two-stage) | 2691.28 | 0.23975 | 286.339ms | 7932 | 4890 | 222063 | 2810.76 | 0.166239 | 2(Loss) | true |
| simdjson (reflection) | 2073.05 | 0.299423 | 369.418ms | 7932 | 2560 | 305603 | 3649 | 0.0548396 | 3(Loss) | true |
| Glaze | 1988.58 | 0.509204 | 387.451ms | 7932 | 640 | 240129 | 3804 | 0.0841928 | 4(Loss) | true |
| simdjson (ondemand) | 1777.01 | 0.233068 | 432.123ms | 7932 | 2560 | 251995 | 4256.9 | 0.119949 | 5(Loss) | true |
