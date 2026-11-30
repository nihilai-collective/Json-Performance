
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2554.11 | 0.0856057 | 148.202ms | 3808 | 160 | 237.05 | 1421.86 | 0.107369 | 1(Win) | true |
| Jsonifier (two-stage) | 2330.3 | 0.157822 | 165.837ms | 3808 | 4890 | 29581.1 | 1558.42 | 0.723516 | 2(Loss) | true |
| Glaze | 2088.52 | 0.0932361 | 178.257ms | 3808 | 320 | 841.077 | 1738.84 | 0.0453094 | 3(Loss) | true |
| simdjson (ondemand) | 1092.74 | 0.128511 | 339.892ms | 3808 | 80 | 1459.25 | 3323.39 | 0.0146709 | 4(Loss) | true |
