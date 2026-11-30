
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1266.81 | 0.373743 | 9659.41ms | 124597 | 1280 | 1.57307e+08 | 93798.4 | 1.3665 | 1(Win) | true |
| Jsonifier (two-stage) | 1170.27 | 0.32466 | 5272.14ms | 124597 | 1280 | 1.39093e+08 | 101536 | 0.973225 | 2(Loss) | true |
| Glaze | 1149.17 | 0.32202 | 5322.2ms | 124597 | 1280 | 1.41913e+08 | 103400 | 0.701949 | 3(Loss) | true |
| simdjson (ondemand) | 922.218 | 0.580811 | 6741.82ms | 124597 | 320 | 1.79212e+08 | 128847 | 1.77463 | 4(Loss) | true |
