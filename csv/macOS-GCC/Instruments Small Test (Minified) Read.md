
----
### Instruments Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2173.75 | 0.782013 | 208.518ms | 4669 | 1280 | 328448 | 2048.4 | 0.69808 | 1(Win) | true |
| Jsonifier (two-stage) | 1464.32 | 0.413737 | 304.597ms | 4669 | 4890 | 773984 | 3040.8 | 2.50727 | 2(Loss) | true |
| Glaze | 1234.91 | 0.678466 | 368.341ms | 4669 | 2560 | 1.53206e+06 | 3605.7 | 3.13197 | 3(Loss) | true |
| simdjson (reflection) | 1178.06 | 0.440558 | 425.807ms | 4669 | 4890 | 1.3559e+06 | 3779.69 | 1.86445 | 4(Loss) | true |
| simdjson (ondemand) | 971.485 | 0.517671 | 441.018ms | 4669 | 1280 | 720598 | 4583.4 | 0.530795 | 5(Loss) | true |
