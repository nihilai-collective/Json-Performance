
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1620.87 | 0.183778 | 201.775ms | 3370 | 320 | 4249.12 | 1982.81 | 0.173666 | 1.85969 | 1(Win) | true |
| Jsonifier (two-stage) | 1503.96 | 0.157317 | 217.2ms | 3370 | 1280 | 14466.1 | 2136.95 | 0.0182762 | 2.00192 | 2(Loss) | true |
| Glaze | 1185.4 | 0.457805 | 271.754ms | 3370 | 2560 | 394392 | 2711.21 | 0.232504 | 2.54559 | 3(Loss) | true |
| simdjson (ondemand) | 1064.1 | 0.137437 | 304.802ms | 3370 | 2560 | 44110.1 | 3020.27 | 0.0271528 | 2.83712 | 4(Loss) | true |
