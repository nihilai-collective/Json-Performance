
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1696.55 | 0.524531 | 3320.89ms | 56369 | 80 | 2.20993e+06 | 31686.4 | 0.74178 | 1(Win) | true |
| Glaze | 1379.36 | 0.675534 | 3948.8ms | 56369 | 320 | 2.21803e+07 | 38972.8 | 1.4325 | 2(Loss) | true |
| Jsonifier (two-stage) | 1148.17 | 0.262228 | 4896.4ms | 56369 | 2560 | 3.8589e+07 | 46820.2 | 0.388086 | 3(Loss) | true |
| simdjson (reflection) | 1061.23 | 0.560073 | 5261.54ms | 56369 | 160 | 1.28786e+07 | 50656 | 1.79901 | 4(Loss) | true |
| simdjson (ondemand) | 852.831 | 0.898836 | 5945.96ms | 56369 | 320 | 1.02723e+08 | 63034.4 | 0.276166 | 5(Loss) | true |
