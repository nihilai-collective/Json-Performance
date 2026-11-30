
----
### CitmCatalog Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 836.418 | 0.0774677 | 370.199ms | 3223 | 4890 | 39630 | 3674.83 | 0.25071 | 3.60982 | 1(Win) | true |
| Jsonifier (two-stage) | 697.415 | 0.110305 | 442.099ms | 3223 | 2560 | 60502.1 | 4407.27 | 0.00531821 | 4.33588 | 2(Loss) | true |
| Glaze | 656.58 | 0.098856 | 471.063ms | 3223 | 2560 | 54826.6 | 4681.37 | 0.0459144 | 4.61061 | 3(Loss) | true |
| simdjson (ondemand) | 538.811 | 0.173962 | 572.98ms | 3223 | 4890 | 481579 | 5704.58 | 0.117457 | 5.61958 | 4(Loss) | true |
