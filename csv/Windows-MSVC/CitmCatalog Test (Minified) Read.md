
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1426.9 | 0.243727 | 8430.95ms | 500299 | 160 | 1.06267e+08 | 334376 | 0.96511 | 1.73485 | 1(Win) | true |
| Jsonifier (two-stage) | 1085.5 | 0.262699 | 5768.03ms | 500299 | 40 | 5.33302e+07 | 439540 | 1.48305 | 2.28055 | 2(Loss) | true |
| Glaze | 601.231 | 0.321067 | 5099.17ms | 500299 | 80 | 5.19349e+08 | 793576 | 1.01085 | 4.11765 | 3(Loss) | true |
| simdjson (ondemand) | 511.191 | 0.358128 | 5923.86ms | 500299 | 40 | 4.46921e+08 | 933355 | 0.331624 | 4.84286 | 4(Loss) | true |
