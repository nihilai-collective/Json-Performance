
----
### Instruments Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Instruments%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier STATISTICAL TIE | 2519.08 | 1.55633 | 6924.99ms | 183677 | 40 | 4.68475e+07 | 69536.4 | 0.37369 | 1(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2484.19 | 0.197851 | 7684.76ms | 183677 | 640 | 1.24565e+07 | 70513.1 | 1.12801 | 1(Tie) | true |
| Glaze | 1733.81 | 0.346089 | 5215.78ms | 183677 | 640 | 7.82461e+07 | 101031 | 1.47243 | 3(Loss) | true |
| simdjson (ondemand) | 909.337 | 0.432347 | 5009.52ms | 183677 | 1280 | 8.87841e+08 | 192633 | 2.44496 | 4(Loss) | true |
