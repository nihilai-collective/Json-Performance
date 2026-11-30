
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2557.3 | 0.386212 | 83.2183ms | 2158 | 2560 | 24730.4 | 804.766 | 0.845761 | 0.934776 | 1(Win) | true |
| Jsonifier (two-stage) | 2166.33 | 0.132769 | 100.071ms | 2158 | 160 | 254.547 | 950.006 | 0.414206 | 1.10953 | 2(Loss) | true |
| Glaze | 2046.72 | 0.0882402 | 106.577ms | 2158 | 160 | 125.962 | 1005.52 | 0.0609506 | 1.17623 | 3(Loss) | true |
| simdjson (ondemand) | 1721.48 | 0.252976 | 124.402ms | 2158 | 30 | 274.397 | 1195.5 | 0.197573 | 1.4036 | 4(Loss) | true |
