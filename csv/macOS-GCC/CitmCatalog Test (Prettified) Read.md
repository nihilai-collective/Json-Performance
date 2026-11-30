
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2769.5 | 0.632356 | 5116.02ms | 1151920 | 160 | 1.00667e+09 | 396662 | 0.934785 | 1(Win) | true |
| Jsonifier (two-stage) | 2250.8 | 0.468696 | 5849.82ms | 1151920 | 160 | 8.37286e+08 | 488074 | 1.15263 | 2(Loss) | true |
| Glaze STATISTICAL TIE | 1820.7 | 0.302202 | 7627.41ms | 1151920 | 640 | 2.12787e+09 | 603372 | 2.11566 | 3(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1808.85 | 0.561822 | 7209.43ms | 1151920 | 80 | 9.31375e+08 | 607322 | 0.157264 | 3(Tie) | true |
| simdjson (ondemand) | 1760.85 | 0.901538 | 7453.31ms | 1151920 | 40 | 1.2654e+09 | 623878 | 0.853542 | 5(Loss) | true |
