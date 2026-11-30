
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 615.179 | 0.324781 | 730.13ms | 4630 | 640 | 347792 | 7177.6 | 0.156285 | 1(Win) | true |
| Jsonifier (two-stage) | 510.302 | 0.197378 | 898.929ms | 4630 | 4890 | 1.42631e+06 | 8652.75 | 0.139096 | 2(Loss) | true |
| simdjson (reflection) | 455.095 | 1.15139 | 934.244ms | 4630 | 160 | 1.99675e+06 | 9702.4 | 0.590164 | 3(Loss) | true |
| Glaze | 440.74 | 0.546423 | 964.794ms | 4630 | 1280 | 3.83587e+06 | 10018.4 | 0.364656 | 4(Loss) | true |
| simdjson (ondemand) DID NOT CONVERGE | 384.566 | 0.386027 | 1067.06ms | 4630 | 1280 | 2.51458e+06 | 11481.8 | 5.43047 | -(Loss) | false |
