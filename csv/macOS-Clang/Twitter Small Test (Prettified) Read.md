
----
### Twitter Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2581.99 | 0.0540304 | 144.671ms | 3808 | 640 | 369.609 | 1406.51 | 0.0917875 | 1(Win) | true |
| Jsonifier (two-stage) | 2240.55 | 0.123768 | 165.429ms | 3808 | 4890 | 19679.4 | 1620.85 | 0.0836505 | 2(Loss) | true |
| Glaze | 2068.41 | 0.127152 | 179.438ms | 3808 | 160 | 797.424 | 1755.74 | 0.00249188 | 3(Loss) | true |
| simdjson (ondemand) | 1108.71 | 0.0632779 | 334.902ms | 3808 | 320 | 1374.71 | 3275.51 | 0.260918 | 4(Loss) | true |
