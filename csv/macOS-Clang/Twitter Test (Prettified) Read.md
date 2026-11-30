
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2550.25 | 0.276778 | 6354.05ms | 631514 | 30 | 1.2817e+07 | 236157 | 0.0747236 | 1(Win) | true |
| Jsonifier (two-stage) | 2288.77 | 0.197533 | 6856.73ms | 631514 | 80 | 2.16138e+07 | 263136 | 0.00257465 | 2(Loss) | true |
| Glaze | 1988.59 | 0.060732 | 7794.35ms | 631514 | 640 | 2.16516e+07 | 302857 | 0.0819447 | 3(Loss) | true |
| simdjson (ondemand) | 1121.2 | 0.0660996 | 6982.87ms | 631514 | 320 | 4.03412e+07 | 537156 | 0.0644187 | 4(Loss) | true |
