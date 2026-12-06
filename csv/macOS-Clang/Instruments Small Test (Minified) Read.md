
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2836.74 | 0.0545445 | 160.811ms | 4669 | 640 | 469.127 | 1569.66 | 0.0240955 | 1(Win) | true |
| Jsonifier (two-stage) | 1833.98 | 0.0494399 | 263.558ms | 4669 | 320 | 461.066 | 2427.89 | 0.190902 | 2(Loss) | true |
| Glaze | 1394.18 | 0.165501 | 351.298ms | 4669 | 40 | 1117.56 | 3193.78 | 0.371102 | 3(Loss) | true |
| simdjson (ondemand) | 627.462 | 0.0468734 | 718.526ms | 4669 | 160 | 1770.3 | 7096.38 | 0.0211331 | 4(Loss) | true |
