
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2324.73 | 0.14031 | 5252.54ms | 500299 | 1280 | 1.06145e+08 | 205238 | 0.100599 | 1.06478 | 1(Win) | true |
| Jsonifier (two-stage) | 1998.42 | 0.0756816 | 6214.48ms | 500299 | 640 | 2.08953e+07 | 238750 | 0.014432 | 1.23866 | 2(Loss) | true |
| Glaze | 1565.44 | 0.168405 | 7892.06ms | 500299 | 80 | 2.10762e+07 | 304786 | 0.137997 | 1.58131 | 3(Loss) | true |
| simdjson (ondemand) | 1543.73 | 0.101105 | 8009.72ms | 500299 | 320 | 3.12476e+07 | 309071 | 0.0581798 | 1.60353 | 4(Loss) | true |
| simdjson (reflection) | 1518.41 | 0.115459 | 8097.34ms | 500299 | 160 | 2.10599e+07 | 314226 | 0.104064 | 1.63029 | 5(Loss) | true |
