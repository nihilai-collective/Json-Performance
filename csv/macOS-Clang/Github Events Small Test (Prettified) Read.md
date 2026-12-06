
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1737.67 | 0.205425 | 125.512ms | 2158 | 80 | 473.55 | 1184.36 | 0.0896303 | 1(Win) | true |
| Jsonifier (two-stage) | 1653.75 | 0.0483489 | 128.232ms | 2158 | 1280 | 463.388 | 1244.46 | 0.0787874 | 2(Loss) | true |
| Glaze | 1575.58 | 0.122532 | 138.105ms | 2158 | 320 | 819.738 | 1306.21 | 0.042567 | 3(Loss) | true |
| simdjson (ondemand) | 1303.23 | 0.310057 | 163.602ms | 2158 | 40 | 958.969 | 1579.17 | 0.0901556 | 4(Loss) | true |
