
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 5338.67 | 0.12887 | 8755.56ms | 466906 | 640 | 7.39395e+06 | 83405.8 | 0.198126 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 5328.65 | 0.0706395 | 8633.3ms | 466906 | 2560 | 8.91991e+06 | 83562.7 | 0.0655547 | 1(Tie) | true |
| simdjson (ondemand) | 3768.15 | 0.493153 | 5830.31ms | 466906 | 160 | 5.43359e+07 | 118169 | 1.32346 | 3(Loss) | true |
| Glaze | 2291.56 | 0.113947 | 5051.32ms | 466906 | 320 | 1.56875e+07 | 194311 | 0.0420427 | 4(Loss) | true |
