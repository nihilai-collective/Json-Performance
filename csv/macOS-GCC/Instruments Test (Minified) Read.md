
----
### Instruments Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Instruments%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2333.83 | 0.612955 | 4823.32ms | 108313 | 320 | 2.35521e+07 | 44260 | 0.0632225 | 1(Win) | true |
| Jsonifier (two-stage) | 1388.85 | 0.377734 | 7450.01ms | 108313 | 2560 | 2.02051e+08 | 74374.7 | 2.35466 | 2(Loss) | true |
| Glaze | 1339.76 | 0.367436 | 7709.27ms | 108313 | 1280 | 1.02726e+08 | 77099.8 | 0.880635 | 3(Loss) | true |
| simdjson (reflection) | 1145.55 | 0.172622 | 9182.72ms | 108313 | 4890 | 1.18477e+08 | 90170.7 | 0.949862 | 4(Loss) | true |
| simdjson (ondemand) | 1047.28 | 0.217002 | 5171.09ms | 108313 | 2560 | 1.17275e+08 | 98632.3 | 1.36573 | 5(Loss) | true |
