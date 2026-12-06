
----
### Apache Builds Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) STATISTICAL TIE | 1782.91 | 0.469297 | 184.189ms | 3370 | 2560 | 183204 | 1802.6 | 0 | 1(Tie) | true |
| Jsonifier STATISTICAL TIE | 1777.79 | 0.490391 | 185.117ms | 3370 | 2560 | 201199 | 1807.8 | 0.506329 | 1(Tie) | true |
| Glaze | 1487.08 | 0.360133 | 222.157ms | 3370 | 2560 | 155080 | 2161.2 | 0.231889 | 3(Loss) | true |
| simdjson (ondemand) | 1275 | 0.310342 | 256.52ms | 3370 | 4890 | 299244 | 2520.68 | 0.305764 | 4(Loss) | true |
| simdjson (reflection) | 1199.12 | 0.485329 | 267.844ms | 3370 | 2560 | 433158 | 2680.2 | 1.47772 | 5(Loss) | true |
