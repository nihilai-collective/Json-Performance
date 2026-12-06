
----
### Github Events Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1138.12 | 0.736517 | 143.459ms | 1691 | 1280 | 139407 | 1416.95 | 0.817121 | 2.12733 | 1(Win) | true |
| Glaze | 1035.97 | 0.591126 | 161.038ms | 1691 | 30 | 2540.23 | 1556.67 | 0 | 2.35604 | 2(Loss) | true |
| Jsonifier (two-stage) | 994.32 | 0.216421 | 175.111ms | 1691 | 160 | 1971.31 | 1621.88 | 0.0385505 | 2.45354 | 3(Loss) | true |
| simdjson (ondemand) | 670.285 | 0.103968 | 254.65ms | 1691 | 320 | 2002.25 | 2405.94 | 0.194452 | 3.64958 | 4(Loss) | true |
