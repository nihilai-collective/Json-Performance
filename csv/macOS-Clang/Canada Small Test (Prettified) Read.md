
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1486.61 | 0.0851005 | 753.61ms | 11579 | 40 | 1598.36 | 7428.05 | 0.00291696 | 1(Win) | true |
| Jsonifier (two-stage) | 1393.2 | 0.0396373 | 798.203ms | 11579 | 80 | 789.606 | 7926.04 | 0.0143494 | 2(Loss) | true |
| Glaze | 1060.22 | 0.0249401 | 1054.01ms | 11579 | 160 | 1079.61 | 10415.4 | 0.00774156 | 3(Loss) | true |
| simdjson (ondemand) | 1058.3 | 0.0701963 | 1048ms | 11579 | 4890 | 262341 | 10434.3 | 0.11345 | 4(Loss) | true |
