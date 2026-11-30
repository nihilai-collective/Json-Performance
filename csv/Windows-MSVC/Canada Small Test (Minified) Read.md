
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 499.634 | 0.165508 | 929.376ms | 4630 | 40 | 8557.69 | 8837.5 | 0.291463 | 4.93958 | 1(Win) | true |
| Jsonifier (two-stage) | 480.295 | 0.180162 | 955.657ms | 4630 | 30 | 8229.89 | 9193.33 | 0.180963 | 5.13636 | 2(Loss) | true |
| simdjson (ondemand) | 163.414 | 0.170309 | 2774.4ms | 4630 | 1280 | 2.71062e+06 | 27020.5 | 0.0138803 | 15.1342 | 3(Loss) | true |
| Glaze | 156.181 | 0.114385 | 2864.44ms | 4630 | 2560 | 2.6772e+06 | 28271.7 | 0.149826 | 15.8344 | 4(Loss) | true |
