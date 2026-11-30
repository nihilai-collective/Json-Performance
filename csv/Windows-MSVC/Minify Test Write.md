
----
### Minify Test Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Minify%20Test.json):

<p align="left"><a href="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Minify%20Test%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 12455.9 | 0.0869562 | 3577.75ms | 466906 | 320 | 309213 | 35748.1 | 0.0332296 | 0.243843 | 1(Win) | true |
| simdjson (ondemand) | 8932.02 | 0.0676386 | 4974.12ms | 466906 | 4890 | 5.55979e+06 | 49851.7 | 0.219368 | 0.340102 | 2(Loss) | true |
| Glaze | 1895.83 | 0.0512824 | 5988.45ms | 466906 | 320 | 4.64247e+06 | 234872 | 0.102288 | 1.60308 | 3(Loss) | true |
