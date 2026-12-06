
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 22484.9 | 0.174169 | 2021.67ms | 466906 | 2560 | 3.04552e+06 | 19803.4 | 0.622961 | 0.109904 | 1(Win) | true |
| simdjson (ondemand) | 19792.7 | 0.316435 | 2321.28ms | 466906 | 640 | 3.24339e+06 | 22497 | 0.472422 | 0.124884 | 2(Loss) | true |
| Glaze | 1587.11 | 0.21182 | 7274.75ms | 466906 | 80 | 2.82531e+07 | 280558 | 0.77542 | 1.55978 | 3(Loss) | true |
