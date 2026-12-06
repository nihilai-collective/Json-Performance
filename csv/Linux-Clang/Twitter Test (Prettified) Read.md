
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2541.61 | 0.10899 | 6152ms | 631514 | 160 | 1.06719e+07 | 236959 | 0.0262951 | 0.973973 | 1(Win) | true |
| Jsonifier (two-stage) | 2150.56 | 0.0565261 | 7248.09ms | 631514 | 1280 | 3.20752e+07 | 280047 | 0.180711 | 1.15107 | 2(Loss) | true |
| Glaze | 1821.18 | 0.125594 | 8420.47ms | 631514 | 80 | 1.38003e+07 | 330696 | 0.050576 | 1.35929 | 3(Loss) | true |
| simdjson (ondemand) | 1161.36 | 0.157666 | 6578.3ms | 631514 | 80 | 5.34809e+07 | 518580 | 1.27047 | 2.13171 | 4(Loss) | true |
