
----
### Canada Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 898.414 | 0.0603464 | 1213.87ms | 4630 | 1280 | 11259.6 | 4914.79 | 0.0151193 | 5.71751 | 26.9175 | 5.70583 | 0.00278989 | 0.000138026 | 6.80008e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 800.586 | 0.104686 | 1276.65ms | 4630 | 320 | 10667.8 | 5515.35 | 0.0216488 | 6.47949 | 29.5974 | 6.05594 | 0.00451809 | 0.000155238 | 7.89687e-05 | 2(Loss) | true |
| simdjson (reflection) | 746.711 | 0.0368197 | 1317.27ms | 4630 | 4890 | 23180.7 | 5913.28 | 0.146853 | 6.90405 | 27.2368 | 5.02571 | 0.0114533 | 8.97057e-05 | 4.29757e-05 | 3(Loss) | true |
| Glaze | 738.151 | 0.0467737 | 1320.43ms | 4630 | 2560 | 20040.9 | 5981.86 | 0.231106 | 6.95868 | 29.886 | 5.69266 | 0.00603284 | 8.72368e-05 | 3.12163e-05 | 4(Loss) | true |
| simdjson (ondemand) | 670.791 | 0.086039 | 1377.94ms | 4630 | 80 | 2566.07 | 6582.55 | 0.0876551 | 7.72647 | 30.506 | 5.87624 | 0.00800756 | 8.90929e-05 | 5.12959e-05 | 5(Loss) | true |
