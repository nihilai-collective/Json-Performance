
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1658.9 | 0.693225 | 128.894ms | 2158 | 2560 | 189344 | 1240.6 | 0.0483403 | 1(Win) | true |
| Jsonifier (two-stage) | 1561.95 | 1.03129 | 135.954ms | 2158 | 1280 | 236339 | 1317.6 | 0.0606796 | 2(Loss) | true |
| simdjson (ondemand) | 1493.6 | 0.515412 | 141.318ms | 2158 | 4890 | 246633 | 1377.9 | 0.34731 | 3(Loss) | true |
| simdjson (reflection) | 1432.22 | 0.580126 | 150.482ms | 2158 | 4890 | 339811 | 1436.95 | 0.0451787 | 4(Loss) | true |
| Glaze | 1391.12 | 1.04832 | 147.584ms | 2158 | 1280 | 307872 | 1479.4 | 0.666848 | 5(Loss) | true |
