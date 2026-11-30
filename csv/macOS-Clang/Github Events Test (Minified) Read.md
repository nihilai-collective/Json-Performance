
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1662.33 | 0.575767 | 3389.44ms | 53331 | 40 | 1.2413e+06 | 30595.8 | 1.03654 | 1(Win) | true |
| Jsonifier (two-stage) | 1436.62 | 0.278506 | 3698.27ms | 53331 | 1280 | 1.24438e+07 | 35402.8 | 0.305495 | 2(Loss) | true |
| Glaze | 1150.18 | 0.949683 | 3974.18ms | 53331 | 320 | 5.64331e+07 | 44219.4 | 0.819721 | 3(Loss) | true |
| simdjson (ondemand) | 760.986 | 0.175368 | 6462.01ms | 53331 | 4890 | 6.7176e+07 | 66834.9 | 0.024691 | 4(Loss) | true |
