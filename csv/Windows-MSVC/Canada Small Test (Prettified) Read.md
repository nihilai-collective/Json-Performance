
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1073.25 | 0.153124 | 1048.28ms | 11579 | 4890 | 1.21378e+06 | 10289 | 0.0425699 | 2.29881 | 1(Win) | true |
| Jsonifier | 1045.04 | 0.122876 | 1094.1ms | 11579 | 30 | 5057.47 | 10566.7 | 0 | 2.36183 | 2(Loss) | true |
| simdjson (ondemand) | 397.216 | 0.364755 | 2917.99ms | 11579 | 320 | 3.29034e+06 | 27800 | 0.329397 | 6.22617 | 3(Loss) | true |
| Glaze | 347.846 | 0.52967 | 3207.5ms | 11579 | 160 | 4.52375e+06 | 31745.6 | 0.116293 | 7.11013 | 4(Loss) | true |
