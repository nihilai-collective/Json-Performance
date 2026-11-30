
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 1297.31 | 0.128427 | 160.845ms | 2158 | 4890 | 20297.2 | 1586.38 | 0.0846229 | 2.3155 | 1(Win) | true |
| Jsonifier (two-stage) | 1247.29 | 0.485237 | 170.683ms | 2158 | 40 | 2564.1 | 1650 | 0.40568 | 2.40884 | 2(Loss) | true |
| Jsonifier | 1217.77 | 0.290186 | 162.397ms | 2158 | 80 | 1924.05 | 1690 | 0.148148 | 2.45232 | 3(Loss) | true |
| simdjson (ondemand) | 984.85 | 0.126632 | 210.781ms | 2158 | 1280 | 8963.15 | 2089.69 | 0.134771 | 3.05889 | 4(Loss) | true |
