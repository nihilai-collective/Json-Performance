
----
### Prettify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Prettify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Prettify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Glaze | 2918.26 | 0.233946 | 6005.92ms | 699405 | 160 | 4.57468e+07 | 228562 | 0.0246043 | 0.84826 | 1(Win) | true |
| Jsonifier | 2242.42 | 0.683716 | 7335.38ms | 699405 | 80 | 3.30876e+08 | 297449 | 0.163741 | 1.1037 | 2(Loss) | true |
| simdjson (ondemand) | 1290.26 | 0.448234 | 7043.64ms | 767297 | 80 | 5.16979e+08 | 567135 | 1.15128 | 1.91822 | 3(Loss) | true |
