
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1321.25 | 0.108766 | 8681.38ms | 461466 | 160 | 2.1e+07 | 333085 | 0.00148425 | 1(Win) | true |
| Jsonifier (two-stage) | 1053.53 | 0.144515 | 5416.37ms | 461466 | 160 | 5.83088e+07 | 417727 | 0.000825904 | 2(Loss) | true |
| Glaze | 859.695 | 0.0780685 | 6562.07ms | 461466 | 320 | 5.11085e+07 | 511912 | 0.167868 | 3(Loss) | true |
| simdjson (ondemand) | 654.337 | 0.0620724 | 8794.92ms | 461466 | 320 | 5.5773e+07 | 672571 | 0.00329647 | 4(Loss) | true |
