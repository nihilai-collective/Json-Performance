
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1374.05 | 0.106425 | 5922.62ms | 83958 | 4890 | 1.88069e+07 | 58271.9 | 0.469135 | 1.8008 | 1(Win) | true |
| Jsonifier (two-stage) | 1326.19 | 0.711562 | 6027.69ms | 83958 | 40 | 7.38244e+06 | 60375 | 0.168676 | 1.86617 | 2(Loss) | true |
| Glaze | 1179.68 | 0.117535 | 6726.56ms | 83958 | 4890 | 3.11196e+07 | 67872.9 | 0.498044 | 2.09768 | 3(Loss) | true |
| simdjson (ondemand) | 1059.91 | 0.228351 | 7650.71ms | 83958 | 1280 | 3.80894e+07 | 75542.8 | 0.406632 | 2.33473 | 4(Loss) | true |
