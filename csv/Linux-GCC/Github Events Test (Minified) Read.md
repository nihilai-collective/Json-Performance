
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1889.33 | 0.148305 | 2712.1ms | 53331 | 1280 | 2.04017e+06 | 26919.8 | 0.00737777 | 1.30895 | 1(Win) | true |
| simdjson (reflection) | 1665.61 | 0.302663 | 3058.1ms | 53331 | 160 | 1.36662e+06 | 30535.5 | 0.0473813 | 1.48503 | 2(Loss) | true |
| Jsonifier (two-stage) | 1463.4 | 0.128722 | 3571.85ms | 53331 | 2560 | 5.12361e+06 | 34754.9 | 0.000756419 | 1.69035 | 3(Loss) | true |
| Glaze | 1401.53 | 0.168821 | 3727.64ms | 53331 | 1280 | 4.80413e+06 | 36289.2 | 0.515441 | 1.76511 | 4(Loss) | true |
| simdjson (ondemand) | 1242.15 | 0.140476 | 4209ms | 53331 | 4890 | 1.6178e+07 | 40945.4 | 0.0607259 | 1.99175 | 5(Loss) | true |
