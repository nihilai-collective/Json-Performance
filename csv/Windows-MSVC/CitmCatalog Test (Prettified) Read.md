
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2365.07 | 0.289642 | 6116.03ms | 1151920 | 160 | 2.89601e+08 | 464492 | 0.48146 | 1.04672 | 1(Win) | true |
| Jsonifier (two-stage) | 2265.58 | 0.324593 | 6226.99ms | 1151920 | 160 | 3.96356e+08 | 484891 | 1.04349 | 1.09269 | 2(Loss) | true |
| Glaze | 1320.56 | 0.351477 | 5355.25ms | 1151920 | 30 | 2.56475e+08 | 831890 | 0.0810058 | 1.87471 | 3(Loss) | true |
| simdjson (ondemand) | 1275.45 | 0.168788 | 5666.2ms | 1151920 | 80 | 1.69079e+08 | 861308 | 0.255352 | 1.94104 | 4(Loss) | true |
