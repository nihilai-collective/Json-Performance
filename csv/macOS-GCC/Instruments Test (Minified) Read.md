
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2663.01 | 0.109982 | 3954.19ms | 108313 | 1280 | 2.32955e+06 | 38789 | 0.479782 | 1(Win) | true |
| Jsonifier (two-stage) | 1820.58 | 0.0828285 | 5731.2ms | 108313 | 1280 | 2.82691e+06 | 56737.6 | 0.12252 | 2(Loss) | true |
| Glaze | 1619.63 | 0.135616 | 6435.66ms | 108313 | 640 | 4.78774e+06 | 63777.2 | 0.100875 | 3(Loss) | true |
| simdjson (reflection) | 1251.18 | 0.24666 | 8938.67ms | 108313 | 1280 | 5.30793e+07 | 82558 | 0.142726 | 4(Loss) | true |
| simdjson (ondemand) | 1211.43 | 0.215296 | 8724.6ms | 108313 | 320 | 1.07841e+07 | 85267.2 | 0.708657 | 5(Loss) | true |
